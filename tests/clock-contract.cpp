// SPDX-License-Identifier: GPL-3.0-or-later
// Independent ABI consumer. No internal provider headers or tables.
#include <infiltratr/temporal_clock_resource.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <dlfcn.h>
#include <fstream>
#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

namespace {
#define CHECK(x) do { if (!(x)) { \
    std::fprintf(stderr, "Clock contract failed on line %d (%s)\n", __LINE__, #x); \
    std::exit(1); } } while (false)

using Module = InfiltratrTemporalClockModule;
using Provider = InfiltratrTemporalClockProvider;
using Instant = std::int64_t;
using Offset = std::int32_t;
constexpr Instant hour_us = 3'600'000'000;
constexpr Instant day_us = 24 * hour_us;
constexpr Instant second_us = 1'000'000;

struct Reference { std::string_view name, character; bool second; };
// Index by ordinary local hour. This table deliberately uses no phase shift.
constexpr Reference hours[]{
    {"Zǐ","子",true},    {"Chǒu","丑",false}, {"Chǒu","丑",true}, {"Yín","寅",false},
    {"Yín","寅",true},   {"Mǎo","卯",false},  {"Mǎo","卯",true},  {"Chén","辰",false},
    {"Chén","辰",true},  {"Sì","巳",false},   {"Sì","巳",true},   {"Wǔ","午",false},
    {"Wǔ","午",true},    {"Wèi","未",false},  {"Wèi","未",true},  {"Shēn","申",false},
    {"Shēn","申",true},  {"Yǒu","酉",false},  {"Yǒu","酉",true},  {"Xū","戌",false},
    {"Xū","戌",true},    {"Hài","亥",false},  {"Hài","亥",true},  {"Zǐ","子",false}
};
static_assert(std::size(hours) == 24);

struct Counts { unsigned formats{}, ticks{}, preserved{}; };
struct Test {
    const Module *module;
    const Provider *p;
    Counts counts{};
    bool matches(const char *tag, Instant us, Offset offset, bool fine,
                 bool vertical, std::string_view expected) const
    {
        char buf[256]{};
        std::size_t n = SIZE_MAX;
        return infiltratr_temporal_clock_format(module,tag,us,offset,fine,vertical,
            -36.4,145.4,buf,sizeof buf,&n) && n == expected.size() && n < sizeof buf
            && buf[n] == '\0' && std::memcmp(buf,expected.data(),n) == 0;
    }

    void civil(Instant us, Offset offset)
    {
        // Floor the instant before adding whole offset seconds. Linux time64
        // can represent these seconds even at both microsecond limits.
        auto whole = us / second_us;
        auto sub = us % second_us;
        if (sub < 0) { --whole; sub += second_us; }
        const std::time_t local = whole + offset;
        std::tm t{};
        CHECK(static_cast<Instant>(local) == whole + offset && gmtime_r(&local, &t));
        const auto &ref = hours[t.tm_hour];
        for (bool fine : {false,true}) {
            for (bool vertical : {false,true}) {
                std::string expected(ref.name);
                if (fine) {
                    expected += vertical ? "\n" : ", ";
                    expected += ref.second ? "second half" : "first half";
                } else expected += vertical ? "\nHour" : " hour";
                CHECK(matches(nullptr,us,offset,fine,vertical,expected));
                ++counts.formats;
            }
            // Walk forward to the first hour with a different visible value.
            const bool same = hours[(t.tm_hour + 1) % 24].character == ref.character;
            const int seconds = (!fine && same ? 7200 : 3600) - 60 * t.tm_min - t.tm_sec;
            const Instant left = seconds * second_us - sub;
            std::uint32_t delay{};
            CHECK(infiltratr_temporal_clock_next_tick(module,us,offset,fine,0,0,&delay));
            CHECK(delay && (delay - 1) * Instant{1000} < left && delay * Instant{1000} >= left);
            ++counts.ticks;
        }
    }

    void boundary_sweep(bool full)
    {
        constexpr Offset offsets[]{INT32_MIN, -43200, -12600, -37, 0, 1, 19800,
                                    20700, 36000, 39600, 50400, INT32_MAX};
        constexpr Instant limits[]{INT64_MIN, INT64_MIN+1, -day_us-1, -day_us,
            -1, 0, 1, day_us-1, day_us, day_us+1, INT64_MAX-1, INT64_MAX};
        constexpr Instant deltas[]{-1'000'001,-1001,-1000,-999,-1,0,1,999,1000,1001,999'999};
        for (auto offset : offsets) {
            for (auto us : limits) civil(us,offset);
            for (Instant hour = 0; hour < 24; ++hour)
                for (auto d : deltas) civil(hour * hour_us - offset * second_us + d,offset);
        }
        if (full)
            for (Instant s = 0; s < 86400; ++s)
                civil(s * second_us + s * 104729 % second_us, 39600);
        std::printf("Civil table passed %u formats and %u delays\n",counts.formats,counts.ticks);
    }

    void buffer(const char *tag, Instant us, bool fine, bool vertical, std::string_view expected)
    {
        std::array<char,128> original{};
        original.fill('X');
        CHECK(expected.size() + 1 < original.size());
        CHECK(matches(tag,us,0,fine,vertical,expected));
        for (bool direct : {false,true}) {
            for (std::size_t cap = 0; cap <= expected.size()+1; ++cap) {
                auto buf = original;
                std::size_t n = SIZE_MAX;
                const auto ok = direct
                    ? p->format(p,tag,us,0,fine,vertical,0,0,buf.data(),cap,&n)
                    : infiltratr_temporal_clock_format(module,tag,us,0,fine,vertical,
                                                         0,0,buf.data(),cap,&n);
                if (cap <= expected.size()) {
                    CHECK(!ok && n == SIZE_MAX && buf == original);
                    ++counts.preserved;
                } else {
                    CHECK(ok && n == expected.size() && !buf[n]);
                    CHECK(!std::memcmp(buf.data(),expected.data(),n));
                    CHECK(!std::memcmp(buf.data()+cap,original.data()+cap,buf.size()-cap));
                }
            }
        }
    }

    void contracts(bool strict)
    {
        const auto *m = infiltratr_temporal_clock_module_metadata(module);
        CHECK(m && !std::strcmp(m->id,"chinese-time"));
        CHECK(!std::strcmp(m->name,"Traditional Chinese Double-Hour Clock"));
        CHECK(m->supports_seconds && !m->requires_latitude && !m->requires_longitude);
        CHECK(p && !std::strcmp(p->clock_id,m->id));
        buffer(nullptr,0,false,false,"Zǐ hour");
        buffer("",0,true,true,"Zǐ\nsecond half");
        buffer("zh_CN",-1,false,false,"子时");
        buffer("ja",0,true,true,"子\n正");
        buffer("zh_TW",hour_us,false,true,"丑\n時");
        buffer("fr_FR",hour_us,true,false,"Chǒu, première moitié");
        buffer("ru_RU",16 * hour_us,true,false,"Shēn, вторая половина");
        buffer("es_ES",13 * hour_us,false,false,"Hora Wèi");
        buffer("de_DE",18 * hour_us,false,false,"Yǒu-Stunde");
        buffer("pt_BR",11 * hour_us,true,false,"Wǔ, primeira metade");
        char text[128] = "untouched";
        std::size_t n = 777;
        std::uint32_t ms = 999;
        CHECK(!p->format(p,nullptr,0,0,false,false,0,0,nullptr,12,&n));
        CHECK(!p->next_tick(p,0,0,true,0,0,nullptr));
        CHECK(!infiltratr_temporal_clock_format(module,nullptr,0,0,false,false,NAN,0,
                                                 text,sizeof text,&n));
        CHECK(!infiltratr_temporal_clock_next_tick(module,0,0,true,0,INFINITY,&ms));
        if (strict) {
            CHECK(!p->format(p,nullptr,0,0,false,false,NAN,0,text,sizeof text,&n));
            CHECK(!p->next_tick(p,0,0,true,0,INFINITY,&ms));
            CHECK(!p->format(nullptr,nullptr,0,0,false,false,0,0,text,sizeof text,&n));
            CHECK(!p->next_tick(nullptr,0,0,true,0,0,&ms));
        }
        CHECK(ms == 999 && n == 777 && !std::strcmp(text,"untouched"));
        CHECK(p->format(p,"zh",0,0,true,false,0,0,text,sizeof text,nullptr));
        CHECK(!std::strcmp(text,"子正"));
        std::printf("Preserved output on %u short buffers\n",counts.preserved);
    }

    // Each row contains six literal Zi readings, grouped by language tags.
    // Replace only the branch. This keeps every separator, accent and word
    // order independent of the production renderer.
    bool languages() const
    {
        std::ifstream input("tests/labels.tsv");
        std::set<std::string> seen;
        std::string line;
        unsigned count[2]{}, wrong[2]{};
        while (std::getline(input,line)) {
            std::istringstream fields(line);
            std::string group, names;
            CHECK(std::getline(fields,group,'\t') && std::getline(fields,names,'\t'));
            CHECK(group == "existing" || group == "variants");
            const unsigned idx = group == "variants";
            std::array<std::string,6> faces;
            for (auto &s : faces) {
                CHECK(std::getline(fields,s,'\t') && !s.empty());
                std::replace(s.begin(),s.end(),'|','\n');
            }
            CHECK(fields.eof());
            std::istringstream tags(names);
            for (std::string tag; tags >> tag;) {
                CHECK(seen.insert(tag).second);
                const auto before = wrong[idx];
                for (unsigned h = 0; h < 24; ++h)
                    for (unsigned mode = 0; mode < 4; ++mode) {
                        const bool fine = mode >= 2;
                        auto expected = faces[mode + (fine && hours[h].second ? 2 : 0)];
                        const bool han = expected.find("子") != std::string::npos;
                        const std::string_view symbol = han ? "子" : "Zǐ";
                        const auto pos = expected.find(symbol);
                        CHECK(pos != std::string::npos);
                        expected.replace(pos,symbol.size(),han ? hours[h].character : hours[h].name);
                        ++count[idx];
                        if (!matches(tag.c_str(),h*hour_us,0,fine,mode%2,expected)) ++wrong[idx];
                    }
                if (before != wrong[idx])
                    std::fprintf(stderr,"%s differs in %u readings\n",tag.c_str(),wrong[idx]-before);
            }
        }
        CHECK(input.eof() && seen.size() == 59 && count[0] == 36*96 && count[1] == 23*96);
        std::printf("Established tags %u/%u, additional tag cases %u/%u\n",
                    count[0]-wrong[0],count[0],count[1]-wrong[1],count[1]);
        return !wrong[0] && !wrong[1];
    }

    void concurrent() const
    {
        constexpr std::array tags{"zh-CN","zh-Hant","ja-JP","en-AU","de","es","fr","ru"};
        constexpr std::array coarse{"子时","子時","子時","Zǐ hour","Zǐ-Stunde","Hora Zǐ","Heure Zǐ","Час Zǐ"};
        constexpr std::array fine{"子正","子正","子正","Zǐ, second half","Zǐ, zweite Hälfte",
                                   "Zǐ, segunda mitad","Zǐ, seconde moitié","Zǐ, вторая половина"};
        std::atomic<bool> ok{true};
        std::vector<std::thread> jobs;
        for (std::size_t i = 0; i < tags.size(); ++i) {
            jobs.emplace_back([&,i] {
                for (unsigned j = 0; j < 10000; ++j) {
                    if (!matches(tags[i],0,0,j%2,false,j%2 ? fine[i] : coarse[i])) ok = false;
                    std::uint32_t delay{};
                    if (!infiltratr_temporal_clock_next_tick(module,-1,0,j%2,0,0,&delay)
                        || delay != (j%2 ? 1U : 3600001U)) ok = false;
                }
            });
        }
        for (auto &job : jobs) job.join();
        CHECK(ok);
        std::puts("160000 concurrent calls across 8 threads passed");
    }
};
} // namespace

int main(int argc, char **argv)
{
    if (argc < 2 || argc > 4) return 2;
    bool full = true, strict = true, offsets = false;
    for (int i = 2; i < argc; ++i) {
        if (!std::strcmp(argv[i],"--offsets")) offsets = true;
        else if (!std::strcmp(argv[i],"--quick")) full = false;
        else if (!std::strcmp(argv[i],"--baseline")) strict = false;
        else return 2;
    }
    using Handle = std::unique_ptr<Module,decltype(&infiltratr_temporal_clock_module_free)>;
    const Handle module(infiltratr_temporal_clock_module_open(argv[1]),infiltratr_temporal_clock_module_free);
    CHECK(module);
    void *lib = dlopen(argv[1],RTLD_NOW | RTLD_LOCAL);
    CHECK(lib);
    auto *sym = dlsym(lib,INFILTRATR_TEMPORAL_CLOCK_PROVIDER_SYMBOL);
    InfiltratrTemporalClockProviderEntry entry = nullptr;
    static_assert(sizeof entry == sizeof sym);
    CHECK(sym);
    std::memcpy(&entry,&sym,sizeof entry);
    Test t{module.get(),entry()};
    if (offsets) {
        // Hold the absolute time fixed. Sweep two local days at one-second
        // steps, one microsecond before each possible second boundary.
        for (Offset offset = -86400; offset <= 86400; ++offset) t.civil(-1,offset);
        CHECK(t.counts.formats == 691204 && t.counts.ticks == 345602);
        std::printf("Offset sweep passed %u formats and %u delays\n",t.counts.formats,t.counts.ticks);
        CHECK(dlclose(lib) == 0);
        return 0;
    }
    t.contracts(strict);
    t.boundary_sweep(full);
    const bool labels_ok = t.languages();
    t.concurrent();
    CHECK(dlclose(lib) == 0);
    return labels_ok ? 0 : 1;
}
