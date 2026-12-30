// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Compatibility observations from the release preceding this rewrite.
// Keep fixed evidence separate from the independent mathematical model.
#include <limits>
namespace observations {
struct Face {
    Input x;
    const char *language;
    size_t capacity;
    bool ok;
    const char *value;
    size_t length;
};
struct Tick { Input x; bool ok; uint32_t ms; };
inline uint32_t wait(const API *p,Input x) {
    context=x.time;
    uint32_t ms=0;
    REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms) && ms);
    return ms;
}
inline void reject(const API *p,Input x) {
    context=x.time;
    std::array<char,512> b{};
    b.fill('@');
    const auto clean=b;
    size_t n=147;
    uint32_t ms=347;
    REQUIRE(!p->format(p,"en",x.time,x.offset,x.fine,x.vertical,x.north,x.east,b.data(),b.size(),&n));
    REQUIRE(!p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms));
    REQUIRE(n==147 && ms==347 && b==clean);
}
inline S guarded(const API *p,Input x,const char *tag) {
    context=x.time;
    return checked_text([&](char *b,size_t cap,size_t *len){
        return p->format(p,tag,x.time,x.offset,x.fine,x.vertical,x.north,x.east,b,cap,len);
    });
}
// The expected text comes from the independent model. A tick must be
// the first changing millisecond. An unavailable reading can retry at 60 s.
inline void transition(const API *p,Input x) {
    context=x.time;
    S mark=reading(x);
    REQUIRE(mark==show(p,x));
    auto stacked=x;
    stacked.vertical=true;
    expect(p,stacked);
    auto ms=wait(p,x);
    REQUIRE(ms<=86400000);
    if(x.time>INT64_MAX-I(ms)*1000) return;
    Input at=x; at.time+=I(ms)*1000;
    Input last=at;last.time-=1000;
    REQUIRE(show(p,last)==mark);
    if(mark.starts_with("N/A")) {
        REQUIRE(ms<=60000 && (ms==60000 || show(p,at)!=mark));
    } else REQUIRE(show(p,at)!=mark);
}
inline void repeat(const API *p) {
    std::array<Input,24> inputs{};
    std::array<S,24> values;
    std::array<uint32_t,24> timers{};
    for(int k=0;k<24;++k) {
        inputs[k]={k*7404013327LL-day,39600,-36.4,145.35,bool(k%2),bool(k&2)};
        values[k]=reading(inputs[k]);
        timers[k]=wait(p,inputs[k]);
    }
    concurrent([&](size_t i) {
        const auto k=i%inputs.size();
        REQUIRE(show(p,inputs[k])==values[k] && wait(p,inputs[k])==timers[k]);
    });
}
} // namespace observations
void regression(const API *p,bool extended) {
    using namespace observations;
    constexpr Time hour=3600*second;
    constexpr Time epoch=1704067200000000LL;
    (void)hour; (void)epoch;
    static constexpr Face faces[] = {
        {{INT64_MIN, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "Chén hour", 10},
        {{INT64_MIN, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "Xū hour", 8},
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "Mǎo hour", 9},
        {{INT64_MIN, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "Chén\nHour", 10},
        {{INT64_MIN, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "Xū\nHour", 8},
        {{INT64_MIN, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "Mǎo\nHour", 9},
        {{INT64_MIN, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "Chén, first half", 17},
        {{INT64_MIN, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "Xū, first half", 15},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "Mǎo, second half", 17},
        {{INT64_MIN, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "Chén\nfirst half", 16},
        {{INT64_MIN, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "Xū\nfirst half", 14},
        {{INT64_MIN, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "Mǎo\nsecond half", 16},
        {{INT64_MAX, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "Shēn hour", 10},
        {{INT64_MAX, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "Yín hour", 9},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "Shēn hour", 10},
        {{INT64_MAX, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "Shēn\nHour", 10},
        {{INT64_MAX, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "Yín\nHour", 9},
        {{INT64_MAX, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "Shēn\nHour", 10},
        {{INT64_MAX, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "Shēn, second half", 18},
        {{INT64_MAX, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "Yín, second half", 17},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "Shēn, first half", 17},
        {{INT64_MAX, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "Shēn\nsecond half", 17},
        {{INT64_MAX, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "Yín\nsecond half", 16},
        {{INT64_MAX, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "Shēn\nfirst half", 16},
        {{-1, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "Wǔ hour", 8},
        {{-1, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "Zǐ hour", 8},
        {{-1, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "Sì hour", 8},
        {{-1, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "Wǔ\nHour", 8},
        {{-1, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "Zǐ\nHour", 8},
        {{-1, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "Sì\nHour", 8},
        {{-1, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "Wǔ, first half", 15},
        {{-1, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "Zǐ, first half", 15},
        {{-1, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "Sì, second half", 16},
        {{-1, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "Wǔ\nfirst half", 14},
        {{-1, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "Zǐ\nfirst half", 14},
        {{-1, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "Sì\nsecond half", 15},
        {{0, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "Wǔ hour", 8},
        {{0, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "Zǐ hour", 8},
        {{0, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "Wǔ hour", 8},
        {{0, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "Wǔ\nHour", 8},
        {{0, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "Zǐ\nHour", 8},
        {{0, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "Wǔ\nHour", 8},
        {{0, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "Wǔ, second half", 16},
        {{0, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "Zǐ, second half", 16},
        {{0, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "Wǔ, first half", 15},
        {{0, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "Wǔ\nsecond half", 15},
        {{0, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "Zǐ\nsecond half", 15},
        {{0, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "Wǔ\nfirst half", 14},
        {{946728000000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "Zǐ hour", 8},
        {{946728000000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "Wǔ hour", 8},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "Zǐ hour", 8},
        {{946728000000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "Zǐ\nHour", 8},
        {{946728000000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "Wǔ\nHour", 8},
        {{946728000000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "Zǐ\nHour", 8},
        {{946728000000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "Zǐ, second half", 16},
        {{946728000000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "Wǔ, second half", 16},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "Zǐ, first half", 15},
        {{946728000000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "Zǐ\nsecond half", 15},
        {{946728000000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "Wǔ\nsecond half", 15},
        {{946728000000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "Zǐ\nfirst half", 14},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "Zǐ hour", 8},
        {{1793102400000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "Wǔ hour", 8},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "Zǐ hour", 8},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "Zǐ\nHour", 8},
        {{1793102400000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "Wǔ\nHour", 8},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "Zǐ\nHour", 8},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "Zǐ, second half", 16},
        {{1793102400000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "Wǔ, second half", 16},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "Zǐ, first half", 15},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "Zǐ\nsecond half", 15},
        {{1793102400000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "Wǔ\nsecond half", 15},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "Zǐ\nfirst half", 14},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, false}, "zh-Hant", 512, true, "巳時", 6},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, true}, "zh-Hant", 512, true, "巳\n時", 7},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, false}, "zh-Hant", 512, true, "巳初", 6},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, true}, "zh-Hant", 512, true, "巳\n初", 7},
        {{-2179154203483188LL, 3600, 51.5, -0.1, false, true}, "zh-Hant", 512, true, "辰\n時", 7},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, false}, "zh-Hant", 512, true, "辰正", 6},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, true}, "zh-Hant", 512, true, "辰\n正", 7},
        {{-1404601749546339LL, 19800, 90, 180, false, true}, "zh-Hant", 512, true, "卯\n時", 7},
        {{-1404601749546339LL, 19800, 90, 180, true, false}, "zh-Hant", 512, true, "卯正", 6},
        {{-1404601749546339LL, 19800, 90, 180, true, true}, "zh-Hant", 512, true, "卯\n正", 7},
        {{-761759134940378LL, 19800, -37.8, 144.9, false, true}, "zh-Hant", 512, true, "未\n時", 7},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, false}, "zh-Hant", 512, true, "未初", 6},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, true}, "zh-Hant", 512, true, "未\n初", 7},
        {{13348279834277LL, 50400, 65, 20, false, false}, "zh-Hant", 512, true, "丑時", 6},
        {{13348279834277LL, 50400, 65, 20, true, false}, "zh-Hant", 512, true, "丑初", 6},
        {{13348279834277LL, 50400, 65, 20, true, true}, "zh-Hant", 512, true, "丑\n初", 7},
        {{806048594475515LL, 50400, -90, -180, false, false}, "zh-Hant", 512, true, "戌時", 6},
        {{806048594475515LL, 50400, -90, -180, true, false}, "zh-Hant", 512, true, "戌正", 6},
        {{806048594475515LL, 50400, -90, -180, true, true}, "zh-Hant", 512, true, "戌\n正", 7},
        {{938781296789123LL, INT32_MAX, 0, 0, false, false}, "zh-Hant", 512, true, "申時", 6},
        {{938781296789123LL, INT32_MAX, 0, 0, true, false}, "zh-Hant", 512, true, "申初", 6},
        {{938781296789123LL, INT32_MAX, 0, 0, true, true}, "zh-Hant", 512, true, "申\n初", 7},
        {{967811696789123LL, 0, -65, -20, false, false}, "zh-Hant", 512, true, "午時", 6},
        {{967811696789123LL, 0, -65, -20, false, true}, "zh-Hant", 512, true, "午\n時", 7},
        {{967811696789123LL, 0, -65, -20, true, true}, "zh-Hant", 512, true, "午\n正", 7},
        {{999002096789123LL, INT32_MIN, 35, 135, false, false}, "zh-Hant", 512, true, "巳時", 6},
        {{999002096789123LL, INT32_MIN, 35, 135, false, true}, "zh-Hant", 512, true, "巳\n時", 7},
        {{999002096789123LL, INT32_MIN, 35, 135, true, true}, "zh-Hant", 512, true, "巳\n初", 7},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, false}, "zh-Hant", 512, true, "子時", 6},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, true}, "zh-Hant", 512, true, "子\n時", 7},
        {{1264355547871228LL, 19800, 51.5, -0.1, true, true}, "zh-Hant", 512, true, "子\n初", 7},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, false}, "zh-Hant", 512, true, "申時", 6},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, true}, "zh-Hant", 512, true, "申\n時", 7},
        {{1711974896789123LL, INT32_MAX, 90, 180, true, true}, "zh-Hant", 512, true, "申\n初", 7},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, false}, "zh-Hant", 512, true, "巳時", 6},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, true}, "zh-Hant", 512, true, "巳\n時", 7},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, true, false}, "zh-Hant", 512, true, "巳初", 6},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, false}, "zh-Hant", 512, true, "巳時", 6},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, true}, "zh-Hant", 512, true, "巳\n時", 7},
        {{1772282096789123LL, INT32_MIN, 65, 20, true, false}, "zh-Hant", 512, true, "巳初", 6},
        {{1833021296789123LL, 0, -90, -180, false, false}, "zh-Hant", 512, true, "午時", 6},
        {{1833021296789123LL, 0, -90, -180, false, true}, "zh-Hant", 512, true, "午\n時", 7},
        {{1833021296789123LL, 0, -90, -180, true, false}, "zh-Hant", 512, true, "午正", 6},
        {{1880832105153851LL, -43200, 0, 0, false, false}, "zh-Hant", 512, true, "巳時", 6},
        {{1880832105153851LL, -43200, 0, 0, false, true}, "zh-Hant", 512, true, "巳\n時", 7},
        {{1880832105153851LL, -43200, 0, 0, true, false}, "zh-Hant", 512, true, "巳初", 6},
        {{1880832105153851LL, -43200, 0, 0, true, true}, "zh-Hant", 512, true, "巳\n初", 7},
        {{2532083696789123LL, 50400, -65, -20, false, true}, "zh-Hant", 512, true, "丑\n時", 7},
        {{2532083696789123LL, 50400, -65, -20, true, false}, "zh-Hant", 512, true, "丑正", 6},
        {{2532083696789123LL, 50400, -65, -20, true, true}, "zh-Hant", 512, true, "丑\n正", 7},
        {{2671611918726149LL, 3600, 35, 135, false, true}, "zh-Hant", 512, true, "午\n時", 7},
        {{2671611918726149LL, 3600, 35, 135, true, false}, "zh-Hant", 512, true, "午初", 6},
        {{2671611918726149LL, 3600, 35, 135, true, true}, "zh-Hant", 512, true, "午\n初", 7},
        {{3401592725921722LL, 3600, 51.5, -0.1, false, true}, "zh-Hant", 512, true, "辰\n時", 7},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, false}, "zh-Hant", 512, true, "辰初", 6},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, true}, "zh-Hant", 512, true, "辰\n初", 7},
        {{4074714011293492LL, 0, 90, 180, false, true}, "zh-Hant", 512, true, "丑\n時", 7},
        {{4074714011293492LL, 0, 90, 180, true, false}, "zh-Hant", 512, true, "丑初", 6},
        {{4074714011293492LL, 0, 90, 180, true, true}, "zh-Hant", 512, true, "丑\n初", 7},
        {{4104822896789123LL, -43200, -37.8, 144.9, false, false}, "zh-Hant", 512, true, "子時", 6},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, false}, "zh-Hant", 512, true, "子正", 6},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, true}, "zh-Hant", 512, true, "子\n正", 7},
        {{INT64_MIN, 19800, 65, 20, false, false}, "zh-Hant", 512, true, "丑時", 6},
        {{INT64_MIN, 19800, 65, 20, true, false}, "zh-Hant", 512, true, "丑初", 6},
        {{INT64_MIN, 19800, 65, 20, true, true}, "zh-Hant", 512, true, "丑\n初", 7},
        {{INT64_MAX, 19800, -65, -20, false, false}, "zh-Hant", 512, true, "巳時", 6},
        {{INT64_MAX, 19800, -65, -20, true, false}, "zh-Hant", 512, true, "巳初", 6},
        {{INT64_MAX, 19800, -65, -20, true, true}, "zh-Hant", 512, true, "巳\n初", 7},
        {{-210866803200000000LL, -43200, 90, 180, false, false}, "zh-Hant", 512, true, "午時", 6},
        {{-210866803200000000LL, -43200, 90, 180, false, true}, "zh-Hant", 512, true, "午\n時", 7},
        {{-210866803200000000LL, -43200, 90, 180, true, true}, "zh-Hant", 512, true, "午\n正", 7},
        {{-210866760000000001LL, 0, -90, -180, false, false}, "zh-Hant", 512, true, "午時", 6},
        {{-210866760000000001LL, 0, -90, -180, false, true}, "zh-Hant", 512, true, "午\n時", 7},
        {{-210866760000000001LL, 0, -90, -180, true, true}, "zh-Hant", 512, true, "午\n初", 7},
        {{-3506760000000000LL, 19800, 35, 135, false, false}, "zh-Hant", 512, true, "酉時", 6},
        {{-3506760000000000LL, 19800, 35, 135, false, true}, "zh-Hant", 512, true, "酉\n時", 7},
        {{-3506760000000000LL, 19800, 35, 135, true, true}, "zh-Hant", 512, true, "酉\n初", 7},
        {{-3506716800000001LL, 19800, -37.8, 144.9, false, false}, "zh-Hant", 512, true, "卯時", 6},
        {{-3506716800000001LL, 19800, -37.8, 144.9, false, true}, "zh-Hant", 512, true, "卯\n時", 7},
        {{-3506716800000001LL, 19800, -37.8, 144.9, true, true}, "zh-Hant", 512, true, "卯\n初", 7},
    };
    static constexpr Tick ticks[] = {
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, true, 54776},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, true, 54776},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, true, 7145225},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, true, 3545225},
        {{-1, 39600, -36.4, 145.4, false, false}, true, 1},
        {{-1, 39600, -36.4, 145.4, true, false}, true, 1},
        {{0, 39600, -36.4, 145.4, false, false}, true, 7200000},
        {{0, 39600, -36.4, 145.4, true, false}, true, 3600000},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, true, 7200000},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, true, 3600000},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, true, 7200000},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, true, 3600000},
    };
    for (const auto &r : faces) {
        auto x=r.x;
        context=x.time;
        std::array<char,514> b;
        b.fill('!');
        const auto clean=b;
        size_t n=123456789;
        REQUIRE(r.capacity<=512);
        bool ok=p->format(p,r.language,x.time,x.offset,x.fine,x.vertical,x.north,x.east,
                          b.data()+1,r.capacity,&n);
        REQUIRE(ok==r.ok && n==r.length);
        if(ok) {
            REQUIRE(n<r.capacity && n==std::strlen(r.value));
            REQUIRE(std::memcmp(b.data()+1,r.value,n+1)==0);
            REQUIRE(b.front()=='!' && b[n+2]=='!');
        } else REQUIRE(b==clean);
    }
    for (const auto &r : ticks) {
        auto x=r.x;
        context=x.time;
        uint32_t delay=123456789;
        REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&delay)==r.ok);
        REQUIRE(delay==r.ms);
    }
    const char *tags[]={nullptr,"","en_AU","ja_JP","zh_TW","zh-Hant-HK","ko_KR","ar_EG",
                        "ru_RU","it_IT","fr_FR","pt_BR","de_DE","es_ES","ZH-TW","jaunty"};
    for(auto tag:tags) for(bool fine:{false,true}) for(bool v:{false,true}) {
        Input x{1798540215111222LL,19800,-36.4,145.35,fine,v};
        REQUIRE(guarded(p,x,tag)==show(p,x,tag));
        REQUIRE(wait(p,x)>0);
    }
    for(double x : {std::numeric_limits<double>::infinity(),std::nan("")}) {
        reject(p,{0,0,x,0,false,false});
        reject(p,{0,0,0,x,true,false});
    }
    for (bool fine:{false,true}) for(bool v:{false,true}) {
        for (Input x : {Input{0,0,0,0,fine,v},Input{epoch,0,90,0,fine,v},Input{-1,0,-36.4,145.4,fine,v}})
            REQUIRE(guarded(p,x,"en")==reading(x));
    }
    std::printf("Matched %zu fixed cases and storage boundaries\n",std::size(faces)+std::size(ticks));
    repeat(p);
    auto civil_test=[&](I us,int offset) {
        I local=mod(us%day+I(offset)*second,day);
        for (bool fine:{false,true}) {
            Input x{us,offset,0,0,fine,false};
            expect(p,x); x.vertical=true; expect(p,x);
            I unit=fine?hour:2*hour;
            I remaining=unit-mod(local+(fine?0:hour),unit);
            REQUIRE(wait(p,x)==(remaining+999)/1000);
        }
    };
    constexpr Time instants[]={INT64_MIN,INT64_MIN+1,-day-1,-day,-60000001,-60000000,
        -1000001,-1000000,-1001,-1000,-999,-1,0,1,999,1000,1001,999999,1000000,
        59999999,60000000,day/2-1,day/2,day-1,day,day+1,INT64_MAX-1,INT64_MAX};
    for(int offset : {INT32_MIN,-43200,-12600,-37,0,1,19800,20700,36000,39600,50400,INT32_MAX}) {
        for(auto us:instants) civil_test(us,offset);
        for(int h=0;h<24;++h)
            for(int delta:{-1000001,-1001,-1000,-999,-1,0,1,999,1000,1001,999999})
                civil_test(h*hour-offset*second+delta,offset);
    }
    if(extended) for(I s=0;s<86400;++s) civil_test(s*second+(s*104729)%second,39600);
    struct Words { const char* tag; const char* forms[6]; };
    static constexpr Words words[] = {
        {"C", {"Zǐ hour", "Zǐ\nHour", "Zǐ, first half", "Zǐ\nfirst half", "Zǐ, second half", "Zǐ\nsecond half"}},
        {"POSIX", {"Zǐ hour", "Zǐ\nHour", "Zǐ, first half", "Zǐ\nfirst half", "Zǐ, second half", "Zǐ\nsecond half"}},
        {"en", {"Zǐ hour", "Zǐ\nHour", "Zǐ, first half", "Zǐ\nfirst half", "Zǐ, second half", "Zǐ\nsecond half"}},
        {"en_AU.UTF-8", {"Zǐ hour", "Zǐ\nHour", "Zǐ, first half", "Zǐ\nfirst half", "Zǐ, second half", "Zǐ\nsecond half"}},
        {"en-GB", {"Zǐ hour", "Zǐ\nHour", "Zǐ, first half", "Zǐ\nfirst half", "Zǐ, second half", "Zǐ\nsecond half"}},
        {"zhx", {"Zǐ hour", "Zǐ\nHour", "Zǐ, first half", "Zǐ\nfirst half", "Zǐ, second half", "Zǐ\nsecond half"}},
        {"jaunty", {"Zǐ hour", "Zǐ\nHour", "Zǐ, first half", "Zǐ\nfirst half", "Zǐ, second half", "Zǐ\nsecond half"}},
        {"fra", {"Zǐ hour", "Zǐ\nHour", "Zǐ, first half", "Zǐ\nfirst half", "Zǐ, second half", "Zǐ\nsecond half"}},
        {"zz", {"Zǐ hour", "Zǐ\nHour", "Zǐ, first half", "Zǐ\nfirst half", "Zǐ, second half", "Zǐ\nsecond half"}},
        {"z", {"Zǐ hour", "Zǐ\nHour", "Zǐ, first half", "Zǐ\nfirst half", "Zǐ, second half", "Zǐ\nsecond half"}},
        {"zh", {"子时", "子\n时", "子初", "子\n初", "子正", "子\n正"}},
        {"zh_CN", {"子时", "子\n时", "子初", "子\n初", "子正", "子\n正"}},
        {"zh-Hans-CN", {"子时", "子\n时", "子初", "子\n初", "子正", "子\n正"}},
        {"zh_SG.UTF-8", {"子时", "子\n时", "子初", "子\n初", "子正", "子\n正"}},
        {"zh-Hans", {"子时", "子\n时", "子初", "子\n初", "子正", "子\n正"}},
        {"zh_CN.UTF-8", {"子时", "子\n时", "子初", "子\n初", "子正", "子\n正"}},
        {"zh_HK", {"子時", "子\n時", "子初", "子\n初", "子正", "子\n正"}},
        {"zh_TW.UTF-8", {"子時", "子\n時", "子初", "子\n初", "子正", "子\n正"}},
        {"zh-MO", {"子時", "子\n時", "子初", "子\n初", "子正", "子\n正"}},
        {"zh-Hant", {"子時", "子\n時", "子初", "子\n初", "子正", "子\n正"}},
        {"zh-Hant-CN", {"子時", "子\n時", "子初", "子\n初", "子正", "子\n正"}},
        {"zh_CN@Hant", {"子時", "子\n時", "子初", "子\n初", "子正", "子\n正"}},
        {"ja", {"子時", "子\n時", "子初", "子\n初", "子正", "子\n正"}},
        {"ja_JP.UTF-8", {"子時", "子\n時", "子初", "子\n初", "子正", "子\n正"}},
        {"de", {"Zǐ-Stunde", "Zǐ\nStunde", "Zǐ, erste Hälfte", "Zǐ\nerste Hälfte", "Zǐ, zweite Hälfte", "Zǐ\nzweite Hälfte"}},
        {"de_DE.UTF-8", {"Zǐ-Stunde", "Zǐ\nStunde", "Zǐ, erste Hälfte", "Zǐ\nerste Hälfte", "Zǐ, zweite Hälfte", "Zǐ\nzweite Hälfte"}},
        {"es", {"Hora Zǐ", "Zǐ\nHora", "Zǐ, primera mitad", "Zǐ\nprimera mitad", "Zǐ, segunda mitad", "Zǐ\nsegunda mitad"}},
        {"es-MX", {"Hora Zǐ", "Zǐ\nHora", "Zǐ, primera mitad", "Zǐ\nprimera mitad", "Zǐ, segunda mitad", "Zǐ\nsegunda mitad"}},
        {"fr", {"Heure Zǐ", "Zǐ\nHeure", "Zǐ, première moitié", "Zǐ\npremière moitié", "Zǐ, seconde moitié", "Zǐ\nseconde moitié"}},
        {"fr_FR.UTF-8", {"Heure Zǐ", "Zǐ\nHeure", "Zǐ, première moitié", "Zǐ\npremière moitié", "Zǐ, seconde moitié", "Zǐ\nseconde moitié"}},
        {"it", {"Ora Zǐ", "Zǐ\nOra", "Zǐ, prima metà", "Zǐ\nprima metà", "Zǐ, seconda metà", "Zǐ\nseconda metà"}},
        {"it-IT", {"Ora Zǐ", "Zǐ\nOra", "Zǐ, prima metà", "Zǐ\nprima metà", "Zǐ, seconda metà", "Zǐ\nseconda metà"}},
        {"pt", {"Hora Zǐ", "Zǐ\nHora", "Zǐ, primeira metade", "Zǐ\nprimeira metade", "Zǐ, segunda metade", "Zǐ\nsegunda metade"}},
        {"pt_BR", {"Hora Zǐ", "Zǐ\nHora", "Zǐ, primeira metade", "Zǐ\nprimeira metade", "Zǐ, segunda metade", "Zǐ\nsegunda metade"}},
        {"ru", {"Час Zǐ", "Zǐ\nЧас", "Zǐ, первая половина", "Zǐ\nпервая половина", "Zǐ, вторая половина", "Zǐ\nвторая половина"}},
        {"ru_RU.UTF-8", {"Час Zǐ", "Zǐ\nЧас", "Zǐ, первая половина", "Zǐ\nпервая половина", "Zǐ, вторая половина", "Zǐ\nвторая половина"}},
        {"zh-Hans-TW", {"子时", "子\n时", "子初", "子\n初", "子正", "子\n正"}},
        {"zh-hans-HK", {"子时", "子\n时", "子初", "子\n初", "子正", "子\n正"}},
        {"zh_TW.UTF-8@Hans", {"子时", "子\n时", "子初", "子\n初", "子正", "子\n正"}},
        {"zh_CN@noTW", {"子时", "子\n时", "子初", "子\n初", "子正", "子\n正"}},
        {"zh-CN-x-Hant", {"子时", "子\n时", "子初", "子\n初", "子正", "子\n正"}},
        {"zh-TWIST", {"子时", "子\n时", "子初", "子\n初", "子正", "子\n正"}},
        {"zh-MOON", {"子时", "子\n时", "子初", "子\n初", "子正", "子\n正"}},
        {"zh-x-HK", {"子时", "子\n时", "子初", "子\n初", "子正", "子\n正"}},
        {"ZH-cn", {"子时", "子\n时", "子初", "子\n初", "子正", "子\n正"}},
        {"ZH-TW", {"子時", "子\n時", "子初", "子\n初", "子正", "子\n正"}},
        {"zh-hant", {"子時", "子\n時", "子初", "子\n初", "子正", "子\n正"}},
        {"zh-tw", {"子時", "子\n時", "子初", "子\n初", "子正", "子\n正"}},
        {"zh-hk", {"子時", "子\n時", "子初", "子\n初", "子正", "子\n正"}},
        {"zh-mo", {"子時", "子\n時", "子初", "子\n初", "子正", "子\n正"}},
        {"zh_CN.utf8@hant", {"子時", "子\n時", "子初", "子\n初", "子正", "子\n正"}},
        {"JA-jp", {"子時", "子\n時", "子初", "子\n初", "子正", "子\n正"}},
        {"Zh-HaNt-CN", {"子時", "子\n時", "子初", "子\n初", "子正", "子\n正"}},
        {"DE-at", {"Zǐ-Stunde", "Zǐ\nStunde", "Zǐ, erste Hälfte", "Zǐ\nerste Hälfte", "Zǐ, zweite Hälfte", "Zǐ\nzweite Hälfte"}},
        {"Es-ES", {"Hora Zǐ", "Zǐ\nHora", "Zǐ, primera mitad", "Zǐ\nprimera mitad", "Zǐ, segunda mitad", "Zǐ\nsegunda mitad"}},
        {"FR_ca", {"Heure Zǐ", "Zǐ\nHeure", "Zǐ, première moitié", "Zǐ\npremière moitié", "Zǐ, seconde moitié", "Zǐ\nseconde moitié"}},
        {"IT-IT", {"Ora Zǐ", "Zǐ\nOra", "Zǐ, prima metà", "Zǐ\nprima metà", "Zǐ, seconda metà", "Zǐ\nseconda metà"}},
        {"PT-br", {"Hora Zǐ", "Zǐ\nHora", "Zǐ, primeira metade", "Zǐ\nprimeira metade", "Zǐ, segunda metade", "Zǐ\nsegunda metade"}},
        {"Ru-ru", {"Час Zǐ", "Zǐ\nЧас", "Zǐ, первая половина", "Zǐ\nпервая половина", "Zǐ, вторая половина", "Zǐ\nвторая половина"}},
    };
    static_assert(std::size(words)==59);
    const S han[]={"子","丑","寅","卯","辰","巳","午","未","申","酉","戌","亥"};
    const S pin[]={"Zǐ","Chǒu","Yín","Mǎo","Chén","Sì","Wǔ","Wèi","Shēn","Yǒu","Xū","Hài"};
    for(auto &r:words) for(int h=0;h<24;++h) for(int k=0;k<4;++k) {
        int index=(h+1)%24/2;
        S wanted=r.forms[k+((h%2==0 && k>=2)?2:0)];
        const S* alphabet=wanted.find(han[0])==S::npos ? pin:han;
        auto start=wanted.find(alphabet[0]);
        REQUIRE(start!=S::npos);
        wanted.replace(start,alphabet[0].size(),alphabet[index]);
        REQUIRE(guarded(p,{h*hour,0,0,0,k>=2,bool(k%2)},r.tag)==wanted);
    }
    concurrent([&](size_t j) {
        const auto &w=words[j%std::size(words)];
        REQUIRE(show(p,{0,0,0,0,true,false},w.tag)==w.forms[4]);
        REQUIRE(show(p,{0,0,0,0,false,false},w.tag)==w.forms[0]);
        REQUIRE(wait(p,{-1,0,0,0,true,false})==1);
        REQUIRE(wait(p,{-1,0,0,0,false,false})==3600001);
    });
    std::puts("59 double-hour tags, 5664 exact readings");
    if(extended) for(int z=-86400;z<=86400;++z) civil_test(-1,z);
    REQUIRE(guarded(p,{0,0,0,0,false,false},nullptr)=="Zǐ hour");
    REQUIRE(guarded(p,{0,0,0,0,true,true},"")=="Zǐ\nsecond half");
    REQUIRE(guarded(p,{-1,0,0,0,false,false},"zh_CN")=="子时");
    REQUIRE(guarded(p,{0,0,0,0,true,true},"ja")=="子\n正");
    REQUIRE(guarded(p,{hour,0,0,0,false,true},"zh_TW")=="丑\n時");
    REQUIRE(guarded(p,{hour,0,0,0,true,false},"fr_FR")=="Chǒu, première moitié");
    REQUIRE(guarded(p,{16 * hour,0,0,0,true,false},"ru_RU")=="Shēn, вторая половина");
    REQUIRE(guarded(p,{13 * hour,0,0,0,false,false},"es_ES")=="Hora Wèi");
    REQUIRE(guarded(p,{18 * hour,0,0,0,false,false},"de_DE")=="Yǒu-Stunde");
    REQUIRE(guarded(p,{11 * hour,0,0,0,true,false},"pt_BR")=="Wǔ, primeira metade");

}
