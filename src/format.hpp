// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "clock.hpp"
#include "locale.hpp"
#include <cstddef>
#include <iterator>
#include <span>
#include <string_view>

namespace branches {
// Keep UTF-8 bytes and their lengths together in read-only memory.
// No pointer relocations, runtime strlen or temporary formatting buffer.
template<std::size_t Capacity>
struct Text {
    char bytes[Capacity]{};
    unsigned char length;

    template<std::size_t N>
    consteval Text(const char (&s)[N]) : length(N - 1) {
        static_assert(N > 1 && N - 1 <= Capacity && Capacity <= 255);
        for (std::size_t i = 0; i < N - 1; ++i) bytes[i] = s[i];
    }
    constexpr std::string_view view() const noexcept { return {bytes, length}; }
};

inline constexpr Text<5> pinyin[] = {
    "Zǐ", "Chǒu", "Yín", "Mǎo", "Chén", "Sì",
    "Wǔ", "Wèi", "Shēn", "Yǒu", "Xū", "Hài"
};
inline constexpr Text<3> native[] = {
    "子", "丑", "寅", "卯", "辰", "巳", "午", "未", "申", "酉", "戌", "亥"
};
static_assert(std::size(pinyin) == 12 && std::size(native) == 12);

struct Words {
    Text<8> hour;
    Text<30> half[2];
};
inline constexpr Words words[] = {
    {"Hour", {"first half", "second half"}},
    {"时", {"初", "正"}},
    {"時", {"初", "正"}},
    {"Stunde", {"erste Hälfte", "zweite Hälfte"}},
    {"Hora", {"primera mitad", "segunda mitad"}},
    {"Heure", {"première moitié", "seconde moitié"}},
    {"Ora", {"prima metà", "seconda metà"}},
    {"Hora", {"primeira metade", "segunda metade"}},
    {"Час", {"первая половина", "вторая половина"}}
};
static_assert(std::size(words) == static_cast<unsigned>(Language::russian) + 1);

[[nodiscard]] constexpr bool format(Face face, Language lang, bool fine, bool vertical,
                                    std::span<char> out, std::size_t *length) noexcept
{
    using enum Language;
    const auto &w = words[static_cast<unsigned>(lang)];
    const bool han = lang == simplified || lang == traditional;
    const auto name = han ? native[face.branch].view() : pinyin[face.branch].view();
    const auto label = fine ? w.half[face.second].view() : w.hour.view();
    std::string_view left = name, right = label;
    std::string_view gap;
    if (vertical) gap = "\n";
    else if (han) gap = {};
    else if (fine) gap = ", ";
    else if (lang == german) gap = "-";
    else if (lang == english) { gap = " "; right = "hour"; }
    else { left = label; gap = " "; right = name; }

    // Resolve the whole reading before the first caller-visible store.
    const std::size_t n = left.size() + gap.size() + right.size();
    if (out.size() <= n) return false;
    auto *p = out.data();
    for (const char c : left) *p++ = c;
    for (const char c : gap) *p++ = c;
    for (const char c : right) *p++ = c;
    *p = '\0';
    if (length) *length = n;
    return true;
}
} // namespace branches
