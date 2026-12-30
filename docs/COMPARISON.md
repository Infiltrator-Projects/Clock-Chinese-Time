> These timings describe a prior release. For the current workload see the [benchmark procedure](reference/REBUILD.md).

# Clock-Chinese-Time 1.0.11 and 1.0.12

The C++20 provider formats each tested language more quickly, keeps the established readings and removes the last runtime library dependency. Calculating the next visible change took about the same time. Both versions already handled the Zǐ interval across midnight correctly.

## Behaviour

| Check per module | C 1.0.11 | C++20 1.0.12 |
| --- | ---: | ---: |
| Original fixtures passed | 164 / 164 | 164 / 164 |
| Full day and boundary displays | 358,848 / 358,848 | 358,848 / 358,848 |
| Full day and boundary delays | 179,424 / 179,424 | 179,424 / 179,424 |
| Additional offset displays | 691,204 / 691,204 | 691,204 / 691,204 |
| Additional offset delays | 345,602 / 345,602 | 345,602 / 345,602 |
| Established tag readings | 3,456 / 3,456 | 3,456 / 3,456 |
| Additional tag readings | 624 / 2,208 | 2,208 / 2,208 |
| Preserved short-buffer failures | 306 / 306 | 306 / 306 |
| Concurrent calls | 160,000 / 160,000 | 160,000 / 160,000 |

The language tests include 36 established tags and 23 targeted cases. Each tag covers all 24 local hours in four modes. For example, `zh-Hans-TW` at midnight used to produce 子時. The explicit simplified script now wins, giving 子时. Uppercase `ZH-TW` now produces 子時 instead of the English reading. Some probes deliberately contain misleading fragments. This set measures a documented change in tag handling. It cannot estimate the frequency of affected users.

## Local builds and packages

| File or dependency | C 1.0.11 | C++20 1.0.12 |
| --- | ---: | ---: |
| Runtime shared libraries | libc.so.6 | None |
| Stripped module | 14,304 bytes | 13,504 bytes |
| Reading guide | 4,987 bytes | 4,250 bytes |
| Total installed file contents | 19,291 bytes | 17,754 bytes |
| Portable trial archive | 7,568 bytes | 7,576 bytes |
| Native trial archive | 8,152 bytes | 8,332 bytes |

File totals exclude filesystem allocation. The installed contents shrank by 1,537 bytes. Compression and metadata made the two trial downloads slightly larger. These sizes describe local builds from the verified source trees. Exact compiler, revision metadata and archive sizes can vary on the release runner.

## Timing

Median nanoseconds per call through the same public Common wrapper. Lower is faster.

| Operation | Portable C | Portable C++20 | Native C | Native C++20 |
| --- | ---: | ---: | ---: | ---: |
| Default | 167.43 | 60.94 | 105.83 | 58.90 |
| Australian English | 215.55 | 57.80 | 117.02 | 60.48 |
| Simplified Chinese | 130.94 | 50.07 | 106.98 | 46.07 |
| Traditional Chinese | 114.61 | 45.38 | 106.38 | 47.84 |
| Japanese | 119.12 | 44.43 | 99.50 | 49.26 |
| Russian | 213.20 | 78.91 | 131.63 | 76.03 |
| Next tick | 9.15 | 8.54 | 7.40 | 7.79 |

Both sets of native timer readings overlap. The C range was 6.98–8.71 ns and the C++20 range was 7.07–8.90 ns. A few timing rounds showed substantial host noise. This clock normally changes only once an hour or once every two hours. Its formatting speedup has little effect on desktop responsiveness.

The test host used Debian 13, GCC 14.2, glibc 2.41 and a virtualised Xeon Platinum 8573C. On 29 December 2026 one process on logical CPU 2 loaded pairs of stripped modules extracted from local packages. Each case warmed up both versions with 10,000 calls, then alternated order across nine pairs of 200,000 calls. The harness checked output checksums. The separate correctness tests compared the actual UTF-8 bytes.

The original [1.0.11 release](https://github.com/Infiltrator-Projects/Clock-Chinese-Time/releases/tag/v1.0.11) portable archive was also checked against its GitHub digest. Its module reproduced the main civil, timing, language, buffer and concurrency results. See the [machine-readable measurements](../VALIDATION-RESULTS.json), [findings](FORENSIC-AUDIT.md) and [reproduction steps](VALIDATION.md).
