// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

namespace branches {
enum class Language : unsigned {
    english, simplified, traditional, german, spanish,
    french, italian, portuguese, russian
};

namespace tags {
constexpr char lower(char c) noexcept
{
    return c >= 'A' && c <= 'Z' ? static_cast<char>(c + ('a' - 'A')) : c;
}

constexpr bool separator(char c) noexcept { return c == '-' || c == '_'; }
constexpr bool boundary(char c) noexcept
{
    return !c || separator(c) || c == '.' || c == '@';
}

// The two-letter primary tag is already consumed. Match exact script
// and territory subtags only. A script takes precedence over geography.
// The conventional POSIX forms zh_TW.UTF-8 and zh_CN@Hant are accepted.
constexpr Language chinese(const char *s) noexcept
{
    bool traditional = false;
    if (separator(*s)) {
        ++s;
        if (lower(s[0]) == 'h' && lower(s[1]) == 'a' && lower(s[2]) == 'n' &&
            (lower(s[3]) == 't' || lower(s[3]) == 's') && boundary(s[4]))
            return lower(s[3]) == 't' ? Language::traditional : Language::simplified;
        if (s[0] && s[1] && boundary(s[2])) {
            const char a = lower(s[0]), b = lower(s[1]);
            traditional = (a == 't' && b == 'w') || (a == 'h' && b == 'k')
                       || (a == 'm' && b == 'o');
            s += 2;
        }
    }
    if (*s == '.') {
        ++s;
        for (unsigned i = 0; i != 32 && *s && *s != '@'; ++i) ++s;
    }
    if (*s == '@' && lower(s[1]) == 'h' && lower(s[2]) == 'a' && lower(s[3]) == 'n'
        && (lower(s[4]) == 't' || lower(s[4]) == 's') && !s[5])
        traditional = lower(s[4]) == 't';
    return traditional ? Language::traditional : Language::simplified;
}
} // namespace tags

[[nodiscard]] constexpr Language language(const char *tag) noexcept
{
    using enum Language;
    if (!tag || !tag[0] || !tag[1] || !tags::boundary(tag[2])) return english;
    const char b = tags::lower(tag[1]);
    switch (tags::lower(tag[0])) {
        case 'z': if (b == 'h') return tags::chinese(tag + 2); break;
        case 'j': if (b == 'a') return traditional; break;
        case 'd': if (b == 'e') return german; break;
        case 'e': if (b == 's') return spanish; break;
        case 'f': if (b == 'r') return french; break;
        case 'i': if (b == 't') return italian; break;
        case 'p': if (b == 't') return portuguese; break;
        case 'r': if (b == 'u') return russian; break;
    }
    return english;
}

static_assert(language("ZH-tw") == Language::traditional);
static_assert(language("zh-Hans-TW") == Language::simplified);
static_assert(language("zh_CN@noTW") == Language::simplified);
static_assert(language("zh-Hant-CN") == Language::traditional);
static_assert(language("jaunty") == Language::english);
static_assert(language("zh_CN.UTF-8@Hant") == Language::traditional);
} // namespace branches
