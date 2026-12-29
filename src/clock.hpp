// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <cstdint>
#include <infiltratr/temporal.h>

namespace branches {
inline constexpr std::uint64_t hour_us = 3'600'000'000ULL;
inline constexpr std::uint32_t hour_ms = 3'600'000U;

struct Face {
    unsigned branch;
    bool second;
};

// The generic Common helper handles negative times and extreme offsets
// without adding offset * 1,000,000 to a possibly near-limit instant.
[[nodiscard]] inline std::uint64_t local_phase(std::int64_t us, std::int32_t offset) noexcept
{
    return static_cast<std::uint64_t>(
        infiltratr_temporal_local_microseconds_of_day(us, offset));
}

// Odd hours begin each pair. At 23 the pair wraps to Zi, and at 00
// the same branch continues into its second half.
[[nodiscard]] constexpr Face face(std::uint64_t phase) noexcept
{
    const auto h = static_cast<unsigned>(phase / hour_us);
    return {h == 23 ? 0U : (h + 1) / 2, (h & 1U) == 0};
}

// phase is in [0, one day). A coarse label lasts a second hour
// when the current hour is odd. Subtracting elapsed whole milliseconds
// from the exact boundary rounds the delay up. At 23:00 with the full
// branch displayed, the boundary is hour 25, or 01:00 the next day.
[[nodiscard]] constexpr std::uint32_t delay_ms(std::uint64_t phase, bool fine) noexcept
{
    const auto h = static_cast<std::uint32_t>(phase / hour_us);
    const auto boundary = h + 1 + (fine ? 0U : h & 1U);
    return boundary * hour_ms - static_cast<std::uint32_t>(phase / 1000);
}

[[nodiscard]] inline std::uint32_t next_tick(std::int64_t us, std::int32_t offset,
                                             bool fine) noexcept
{
    return delay_ms(local_phase(us, offset), fine);
}

static_assert(face(0).branch == 0 && face(0).second);
static_assert(face(23 * hour_us).branch == 0 && !face(23 * hour_us).second);
static_assert(face(23 * hour_us - 1).branch == 11);
static_assert(delay_ms(23 * hour_us, false) == 2 * hour_ms);
static_assert(delay_ms(24 * hour_us - 1, false) == hour_ms + 1);
static_assert(delay_ms(24 * hour_us - 1, true) == 1);
static_assert(delay_ms(hour_us - 1001, false) == 2);
} // namespace branches
