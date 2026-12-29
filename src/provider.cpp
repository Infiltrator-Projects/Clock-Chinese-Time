// SPDX-License-Identifier: GPL-3.0-or-later
#include "format.hpp"
#include <infiltratr/temporal_clock_resource.h>

namespace {
using Provider = InfiltratrTemporalClockProvider;
using Metadata = InfiltratrTemporalResourceMetadata;
inline constexpr char id[] = "chinese-time";

// Match the Common v1 finite-coordinate precondition even for direct users.
// Neither coordinate participates in the local clock reading.
bool render(const Provider *self, const char *locale, std::int64_t us,
            std::int32_t offset, bool fine, bool vertical, double lat, double lon,
            char *out, std::size_t capacity, std::size_t *length) noexcept
{
    if (!self || !out || !capacity || !__builtin_isfinite(lat) || !__builtin_isfinite(lon))
        return false;
    const auto value = branches::face(branches::local_phase(us, offset));
    return branches::format(value, branches::language(locale), fine, vertical,
                            {out, capacity}, length);
}

bool tick(const Provider *self, std::int64_t us, std::int32_t offset, bool fine,
          double lat, double lon, std::uint32_t *milliseconds) noexcept
{
    if (!self || !milliseconds || !__builtin_isfinite(lat) || !__builtin_isfinite(lon))
        return false;
    *milliseconds = branches::next_tick(us, offset, fine);
    return true;
}

constexpr Metadata metadata{
    .struct_size = sizeof(Metadata),
    .abi_version = INFILTRATR_TEMPORAL_RESOURCE_METADATA_ABI,
    .kind = INFILTRATR_TEMPORAL_RESOURCE_CLOCK,
    .id = id, .name = "Traditional Chinese Double-Hour Clock",
    // The host uses its seconds switch to select the finer of two readings.
    .supports_seconds = true, .requires_latitude = false, .requires_longitude = false
};
constexpr Provider provider{
    .struct_size = sizeof(Provider),
    .abi_version = INFILTRATR_TEMPORAL_CLOCK_PROVIDER_ABI,
    .clock_id = id, .format = render, .next_tick = tick
};
} // namespace

extern "C" [[gnu::visibility("default")]]
const InfiltratrTemporalResourceMetadata *infiltratr_temporal_resource_metadata_v1() noexcept
{
    return &metadata;
}

extern "C" [[gnu::visibility("default")]]
const InfiltratrTemporalClockProvider *infiltratr_temporal_clock_provider_v1() noexcept
{
    return &provider;
}
