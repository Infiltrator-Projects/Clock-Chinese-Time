# Traditional Chinese Double-Hour Clock · reference edition

[Overview](../../README.md) · [Reconstruction and conformance](REBUILD.md) · [Coverage register](COVERAGE.md)

## Origins and interpretation

The twelve Earthly Branches name successive two-hour intervals. Zǐ straddles midnight and Wǔ straddles noon. Half-hour terminology in the context of a double hour refers here to one of its two complete civil hours. A calendar’s day rollover is a separate choice.

## Construction and inverse conversion

Let h be the local civil hour. The branch index is floor(((h+1) mod 24)/2). Odd h gives the first half and even h the second. The left boundary of index b is (2b−1) mod 24 hours. Fine mode changes at every local hour. Coarse mode changes only at odd hours. For coarse timing apply the two-hour grid to P shifted forward by one hour.

## Worked example

At 22:59:59 the branch is Hài. At 23:00 it becomes Zǐ, first half. At midnight it is Zǐ, second half. In coarse mode the label remains Zǐ hour until 01:00. At 15:00 the index is 8, Shēn.

## Scope and uncertainty

No seasonal adjustment, local solar correction or interpretation of a horoscope is performed. The caller’s civil offset defines the whole phase.

## Display conventions

Use the ordered branch and half labels in the vocabulary. In English use name plus space and hour, or name plus comma and space and half. Vertical uses a newline and capital Hour. Chinese joins without a space, German coarse uses a hyphen. Other translated coarse forms place the translated unit first. Vertical always places the name first.

### Ordered vocabulary and tables

Branch order is 子 丑 寅 卯 辰 巳 午 未 申 酉 戌 亥, romanised Zǐ Chǒu Yín Mǎo Chén Sì Wǔ Wèi Shēn Yǒu Xū Hài. Traditional Chinese is selected by Hant or a traditional region, with an explicit script taking precedence. Japanese uses the traditional written form.

| Language | Whole | First | Second |
| --- | --- | --- | --- |
| en | Hour | first half | second half |
| zh-Hans | 时 | 初 | 正 |
| zh-Hant or ja | 時 | 初 | 正 |
| de | Stunde | erste Hälfte | zweite Hälfte |
| es | Hora | primera mitad | segunda mitad |
| fr | Heure | première moitié | seconde moitié |
| it | Ora | prima metà | seconda metà |
| pt | Hora | primeira metade | segunda metade |
| ru | Час | первая половина | вторая половина |

## Time coordinate and quantisation

Use signed 64-bit POSIX microseconds U from UTC 1 January 1970 and a signed 32-bit civil offset Z in seconds east. D=86400000000 microseconds. Never add Z to an unbounded epoch before reducing the instant. Use floor division and positive remainder. For instance, −1 μs belongs to the last instant of the preceding nominal day. Calendar dates for the solar equations use J=2440588+floor(U/D).

```text
utc_phase   ← U mod D
local_phase ← (utc_phase + 1000000 Z) mod D
mod(a,b)    ← a − b floor(a/b)
```

The remainder lies in [0,D). A local clock uses local_phase for P. An absolute, meridian or astronomical clock uses its specified reference. Computer arithmetic that truncates signed division towards zero must add D when the machine remainder is negative. Avoid negating the smallest signed integer. Time zones and future civil-rule changes belong to the caller.

### Equal subdivisions and the inverse problem

For a uniform N-step day, the completed index i=floor(PN/D) has precise microsecond boundaries. The first represented instant in bucket i is ceil(iD/N). The first instant of the next bucket is ceil((i+1)D/N). Bucket N wraps to the following day. Use integer quotients and a remainder test for ceilings. An inverse timestamp requires the day number as well as the reading. If a phase shift was applied, remove it before choosing the UTC day. For a clock with equal units of u microseconds, the wait is u−(P mod u). Being exactly on the boundary means a full unit remains.

### Scheduling on the millisecond grid

A delay of n milliseconds means evaluate again at U+1000n. For a known positive wait w return ceil(w/1000), with minimum one. A display transition 1 μs away and one 1000 μs away both request 1 ms. At 1001 μs request 2 ms. Check representability before adding a proposed delay. The timer reports a duration, never an absolute timestamp.

For changing solar coordinates recompute the face at each trial. Start with a nearby bracket and keep the earliest candidate, including a change of availability, source-date expiry or crossing of midnight. Within one monotone interval bisect the positive integer grid until the endpoints differ by one millisecond. If a discontinuity can split the interval, split first and test each piece in order. The mathematical fallback is a forward millisecond scan. A retry while unavailable may leave the face unchanged. Trigger a fresh evaluation after a changed user setting or location.

## Provider interface

The module is `Traditional Chinese Double-Hour Clock.so`. Its stable identifier is `chinese-time`. The precise C declarations are included in [the interface snapshot](../../interface/infiltratr/temporal_clock_resource.h) and the [resource metadata header](../../interface/infiltratr/temporal_resource.h), taken from Common commit `d86d4861c71677421f9e2ce2eb9899d02f3164ed`. Common supplies declarations. The published temporal provider ABI is version 1. Common’s filesystem version number is independent of this contract.

Export exactly `infiltratr_temporal_resource_metadata_v1` and `infiltratr_temporal_clock_provider_v1` with C linkage. Both functions take no arguments and return pointers to immutable, process-lifetime tables. Use the native structure sizes including padding and ABI number 1. The metadata kind is 2. Set ID, exact display name `Traditional Chinese Double-Hour Clock` and the flags below. Use the same ID in the callback table. Apply the CLOCK_RESOURCE_1 symbol version.

The metadata flags in order are supports_seconds=true, requires_latitude=false and requires_longitude=false. A fine setting can mean an extra subdivision rather than an SI second. Pass finite coordinate placeholders even for unused fields. For required coordinates enforce −90…90 degrees latitude and −180…180 degrees longitude, inclusive. Refuse missing required coordinates. A valid location with no crossing follows the unavailable rule. An invalid input reports failure.

The clock table stores size, version, clock ID, format and next_tick. Format takes self, locale, U, Z, fine, vertical, latitude, longitude, destination, capacity and optional length. Next_tick takes self, U, Z, fine, latitude, longitude and the output address of an unsigned 32-bit millisecond delay. Layout does not affect the timer. Keep computations re-entrant.

### Buffer and failure contract

A successful text return writes UTF-8, one NUL terminator and, if requested, the byte count excluding that terminator. Compute the entire length before writing. For a label requiring n bytes, n bytes of storage must fail and n+1 must succeed. Leave all outputs, lengths and guard bytes untouched on failure. Use caller-owned storage and avoid exceptions across the C boundary. Reject missing mandatory output pointers and guard arithmetic before committing results.

## Evidence and reproducibility

A test-only calculation in [reference.hpp](../../tests/reference.hpp) produces the expected face. The input sequence runs through 146097 UTC dates beginning on 1 January 2000 at two requested precisions. Locations, offsets and phases vary. This covers one Gregorian repeat of the civil input calendar. Solar geometry, rotation and geography have separate uncertainty. The samples do not cover every instant in each day.

Separate timer cases exercise both layouts, dates before the epoch, microsecond offsets on each side of boundaries, extreme civil offsets and the 2038 signed-second boundary. For every returned wait the suite compares readings on an interior grid, on the preceding millisecond and at the proposed wake. A valid retry can leave an unavailable reading unchanged. The extended run also compares 80000 readings across eight threads. The independent offset sweep covers each integral offset from −86400 to +86400 seconds.

## Sources and editions

The historical references record conventions and provide checks on interpretation. The exact epoch, boundaries, vocabulary and representation above define this software edition. A published observation, an extended calculation and a product display decision have distinct evidentiary value. External links supply provenance. The reconstruction procedure uses local files.

- [Hong Kong Observatory · stems and branches](<https://www.hko.gov.hk/en/gts/time/stemsandbranches.htm>)
- [Chinese calendar and timekeeping systems](<https://www.degruyterbrill.com/document/doi/10.1515/9783110791853-003/pdf#page=15>)
