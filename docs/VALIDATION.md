# Qualification and reproduction

Run from the repository root with the pinned Common checkout. The tests load the shared object through the public Common interface. They also check the provider's own operation table directly.

```sh
make -j4 check
make -j4 audit-authorities
make -j4 sanitise
make -j4 release
```

## What each check establishes

- The 84 reference and 80 accuracy fixtures are unchanged. The source and release manifests cover the test inputs. A missing group or an unexpected fixture count fails the check.
- The [C++ test consumer](../tests/clock-contract.cpp) floors the input microseconds to whole seconds before adding the signed offset. Linux `gmtime_r` and a literal 24-row table determine the expected reading independently of the production implementation.
- One pass covers every second in a day with varying fractional microseconds. Another crosses 12 offsets with 12 limit cases and 11 points around each of 24 boundaries. Every instant exercises four layouts and two timers. The previous millisecond must be too soon and the returned delay sufficient.
- The separate offset sweep holds the instant at one microsecond before the Unix epoch while moving the offset through every integer from −86,400 to +86,400 seconds. `make audit-authorities` runs the regular checks and this sweep. The original authority-only invocation on this repository reported zero fixtures. The new target runs explicit checks against the project's civil model.
- [Language data](../tests/labels.tsv) gives complete horizontal and vertical Zǐ readings in six columns. A vertical bar denotes a newline. The independent table substitutes each hour's actual character or pinyin. The 36 established tags and 23 additional cases are scored separately.
- Buffer tests try every insufficient capacity, the exact fit including NUL and untouched bytes beyond the write. Further cases cover absent destinations, null callback context, optional length outputs and non-finite coordinates. Eight threads mix 80,000 readings and 80,000 timer calls on one loaded module.
- The binary check requires two versioned exports, no undefined dynamic symbols, no shared libraries and no dynamic initialisers. Package checks verify the stripped payload, original release checks, the absence of ICU, metadata and the two installed files. GitHub runs the installer in build-only mode and tests upgrade, removal and purge under a disposable dpkg root.

## Side-by-side comparison

Build the C and C++ versions in separate clean checkouts. Use `make deb` for the portable profile or `make native-deb` for the trained profile. Extract each archive into its own directory using `dpkg-deb -x`. Set `old` and `new` to the absolute paths of the extracted modules, then use the C++ checkout.

```sh
make -j4 build/clock-contract build/benchmark
build/clock-contract "$new"
build/clock-contract "$new" --offsets
build/clock-contract "$old" --baseline --offsets
build/clock-contract "$old" --baseline
build/benchmark "$old" "$new"
```

The 1.0.11 language comparison intentionally exits nonzero for the extended rules. `--baseline` skips checks specific to newly enforced direct callback preconditions. Both versions receive the same expected readings. `--quick` omits the full-day sweep for development. Timing data and limitations appear in the [comparison](COMPARISON.md).

## Scope

The local sandbox maps one user ID. The isolated dpkg trial therefore repacked the same files under that owner. The original archives were tested separately and GitHub uses them unmodified. AddressSanitizer and UndefinedBehaviorSanitizer ran locally with leak detection disabled under the tracer. The GitHub workflow runs the sanitiser target with its normal defaults. Live desktop display and other architectures are outside these runs.
