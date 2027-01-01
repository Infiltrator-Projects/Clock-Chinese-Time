# Traditional Chinese Double-Hour Clock

The twelve Earthly Branches name successive two-hour intervals. Zǐ straddles midnight and Wǔ straddles noon. Half-hour terminology in the context of a double hour refers here to one of its two complete civil hours. A calendar’s day rollover is a separate choice.

The InfiltratorOS clock resource `chinese-time` implements the rules in the [Traditional Chinese Double-Hour Clock manual](docs/GUIDE.pdf). The PDF includes the historical convention, calculations, numerical limits, worked examples, vocabulary, public interface, reconstruction procedure and tests.

- [History, cultural use and regional variants](docs/HISTORY.md) · also in the [manual](docs/GUIDE.pdf#page=13) from page 13
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/Traditional Chinese Double-Hour Clock.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

No seasonal adjustment, local solar correction or interpretation of a horoscope is performed. The caller’s civil offset defines the whole phase.

## Installed files

The portable and native packages install `/System/Libraries/Clocks/Traditional Chinese Double-Hour.so` and `/System/Resources/Manuals/Clocks/Traditional Chinese Double-Hour.pdf`. The package identifier remains `clock-chinese-time`.
