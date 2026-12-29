# Traditional Chinese Double-Hour Clock

This InfiltratorOS clock displays the twelve Earthly Branches using local civil time. Each branch lasts two hours. The first, Zǐ, begins at 23:00 and continues through midnight.

| Local time | Whole branch | First or second hour | Chinese fine display |
| --- | --- | --- | --- |
| 22:59 | Hài hour | Hài, second half | 亥正 |
| 23:00 | Zǐ hour | Zǐ, first half | 子初 |
| 00:00 | Zǐ hour | Zǐ, second half | 子正 |
| 01:00 | Chǒu hour | Chǒu, first half | 丑初 |

The host's **seconds** setting selects the finer reading. Each half lasts one ordinary hour. Vertical layout places the descriptive text below the branch.

[Illustrated guide](docs/GUIDE.pdf) · [Comparison with 1.0.11](docs/COMPARISON.md) · [Engineering documentation](docs/README.md)

## Integration

| Property | Value |
| --- | --- |
| Stable ID | `chinese-time` |
| Interface | Common clock provider v1, two C entry points |
| Implementation | C++20 with fixed storage and integer arithmetic |
| Module | `/System/Resources/Clocks/Traditional Chinese Double-Hour Clock.so` |
| Guide | `/System/Resources/Documentation/Clock-Chinese-Time.pdf` |

The application supplies a signed microsecond timestamp, the current civil UTC offset in seconds, a language and the layout. The clock supplies the reading and the delay until the next visible change. Recalculate when the offset changes. The module has no imported symbols or shared library requirements. It uses no locale files, ICU, network access or geographic location.

## Build and test

On Linux use GNU Make, Bash, Git, matching GCC and G++ with C++20 and LTO, binutils and Debian package tools. The unchanged Common 1.19.98 submodule supplies the ABI headers, generic arithmetic and shared checks at build time.

```sh
git submodule update --init --depth 1 -- common
make -j4 check
make -j4 audit-authorities
make -j4 sanitise
```

The default build produces `build/Traditional Chinese Double-Hour Clock.so`. [Test scope and reproduction](docs/VALIDATION.md).

## Packages

Use `make deb` for portable amd64 or `make native-deb` for a local CPU build with two-pass profile feedback. From a clean checkout with an empty `dist/` directory, `make release` creates the portable package and an installer that fetches the exact source revisions. The installer supports `--build-only`. [Packaging and installation](docs/PACKAGING.md).

## Illustrated manual

The pinned Common renderer generates the manual from [GUIDE.json](docs/GUIDE.json). The [illustration](docs/ILLUSTRATION.svg) shows the twelve branch names, their local start times and the two readings across midnight. Both packages include the same reviewed [PDF](docs/GUIDE.pdf). The [authoring tools](docs/PACKAGING.md#regenerating-the-manual) are only needed to edit the guide.

## Licence

[GPL-3.0-or-later](LICENSE).
