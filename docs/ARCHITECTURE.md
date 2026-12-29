# Architecture

| Component | Responsibility |
| --- | --- |
| Application | Supplies instant, current offset, tag, layout and granularity. Schedules refreshes and handles external changes. |
| Common | Provides the existing resource ABI, loader, validation and generic conversion to local microseconds of day. |
| [Provider](../src/provider.cpp) | Publishes constant metadata and the immutable operation table. Validates arguments at the ABI boundary. |
| [Clock](../src/clock.hpp) | Maps the local phase to an Earthly Branch and first or second hour. Calculates the next visible boundary. |
| [Language selection](../src/locale.hpp) | Resolves complete primary, script and region tokens, including a bounded POSIX codeset scan. |
| [Formatter](../src/format.hpp) | Combines the selected branch, separator and label in caller-owned storage. |

## Interface and lifetime

The shared object exports only `infiltratr_temporal_resource_metadata_v1` and `infiltratr_temporal_clock_provider_v1` with C linkage and the original `CLOCK_RESOURCE_1` symbol version. The host's `supports_seconds` field continues to signal the choice of two granularities. No C++ objects or exceptions cross the interface.

The provider owns no mutable state. Its UTF-8 data lives in constant arrays. A compile-time constructor checks literal lengths and stores bytes next to their lengths. The table has no per-word pointers to relocate. The compiler can discard unused Common code when linking the static archive. The installed module has no startup procedures, external imports or heap requirements.

## Failure behaviour

Direct calls require a valid provider pointer and finite coordinate values, matching the public wrapper. Any finite coordinates give the same reading. A missing destination, zero capacity or insufficient room including the NUL fails before the clock writes to the output. A successful length excludes the NUL. Callers may omit the length. Failed timing calls preserve their destination.

## Build behaviour

The Makefile tracks the actual shared object, including spaces in its name. Common's own build determines which archive members need updates. A configuration change invalidates the option stamp. During aggressive builds only the temporary training executable collects profiles. The final link uses the measured data and excludes the profiling runtime.
