# Source and provenance

The baseline for the C++20 implementation is [Clock-Chinese-Time 1.0.11](https://github.com/Infiltrator-Projects/Clock-Chinese-Time/tree/44f34318e9dd5aa3dd36ef98f1ecec146a4da034). Its [historical manifest](https://github.com/Infiltrator-Projects/Clock-Chinese-Time/blob/44f34318e9dd5aa3dd36ef98f1ecec146a4da034/SOURCE-MANIFEST.json) records the extraction from Common 1.19.78 and the original comparison of 608 observations. The original source was `resources/temporal/src/clocks/chinese-time-clock.c` at [8d606621](https://github.com/Infiltrator-Projects/Libraries/tree/8d60662114e3052380f6f88ad3cacd9732ae7131).

The current [manifest](SOURCE-MANIFEST.json) lists the implementation and actual build pin. The [Common 1.19.98 revision](https://github.com/Infiltrator-Projects/Libraries/tree/d86d4861c71677421f9e2ce2eb9899d02f3164ed) matches the 1.0.11 gitlink. No Common sources were changed. The GPL licence, version script, module identity and four fixture files are retained.

The clock model, vocabulary, formatting and test oracle belong to this repository. The ABI adapter, benchmark harness, build and release machinery adapt the project's [Clock-Standard-12 C++20 work](https://github.com/Infiltrator-Projects/Clock-Standard-12/tree/46edc203e861193c16e462901d42e77243c9112f) for this resource. The two clocks build independently.

[Guide text](docs/GUIDE.json) and the [installed page](docs/GUIDE.pdf) describe the same model. The page includes outlined example characters from Noto Sans CJK SC and requires no CJK language pack. Both are tracked inputs. Refresh the input checksums with `bash tools/refresh-inputs.sh` after reviewing intentional source, fixture or guide changes. The build only verifies those checksums.
