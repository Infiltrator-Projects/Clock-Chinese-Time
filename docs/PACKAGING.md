# Packaging and installation

The package `infiltrator-clock-chinese-time` owns two files.

- `/System/Resources/Clocks/Traditional Chinese Double-Hour Clock.so`
- `/System/Resources/Documentation/Clock-Chinese-Time.pdf`

Its `Replaces` field supports transfer from `infiltrator-calendar-resources`. Neither build has maintainer scripts or runtime package requirements. The existing Common static archive is a build input. The installed clock does not access it.

| Target | Purpose |
| --- | --- |
| `make deb` | Portable amd64 with generic tuning, -O2 and LTO |
| `make native-deb` | Host-specific code with -O3, LTO and two-pass profile feedback |
| `make release` | Portable package and a text installer in an initially empty dist directory |

## Native installer

The installer retrieves and checks the exact source commit, the Common submodule URL and revision, and the version. The default `aggressive` profile instruments a disposable training executable. It performs 172,800 real callback calls before the provider is recompiled using measured execution counts. A missing profile fails the build. The `native` profile uses local CPU tuning without training. Both use the `+native1` version suffix. The `portable` profile creates a generic amd64 package.

With the development tools installed, the following command builds and validates a local package without installing anything.

```sh
bash clock-chinese-time-1.0.13-native-installer.run --build-only --output ./packages
```

Normal installation runs from an ordinary account. It can use apt and sudo to provide missing build tools and install the resulting package. The operating system worker can supply `--system-package-mode`. Use `--jobs N` to choose build parallelism. The installer needs network access. The installed module works offline.

## Release checks

The workflow checks out the pinned revision and runs the generated installer against it. It checks the portable and native Debian payloads and installs them under a temporary dpkg root. It verifies ownership, file digests, upgrades and removal in both orders. Only a successful run on main can publish a release. The preview artifact includes the portable archive, the native installer and the machine-readable contract.

## Regenerating the manual

This step is for documentation authors. Ordinary builds and installations use the checked-in PDF and require no new tools. The authoring workstation needs the pinned Common submodule, jq, Ghostscript, Fontconfig, FontTools, Noto Sans CJK SC, Inkscape, qpdf and Poppler utilities.

From the repository root, run `bash docs/render-guide.sh`. It calls the pinned Common renderer on [GUIDE.json](GUIDE.json) and places [the diagram](ILLUSTRATION.svg) in the reserved space. It checks the page count, text boundaries, PDF structure and diagram labels. Review `build/GUIDE.pdf` at full size, including the twelve branch names, their local start times and the two readings across midnight.

After reviewing the page, copy it to `docs/GUIDE.pdf` and run `bash tools/refresh-inputs.sh`. Check the changed hashes and run `make check`. Packaging uses Common's guide helper and compares the result byte for byte with the reviewed PDF.
