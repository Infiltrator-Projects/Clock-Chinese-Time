> Historical record from an earlier revision. Its test paths, dependencies and results belong to that revision. See the [current reference and test scope](reference/COVERAGE.md).

# Findings from the 1.0.11 comparison

The [C provider](https://github.com/Infiltrator-Projects/Clock-Chinese-Time/blob/44f34318e9dd5aa3dd36ef98f1ecec146a4da034/src/provider.c) and its replacement implement the same local civil model. Both pass the complete day and boundary comparisons. Zǐ already began correctly at 23:00.

| Observation | Consequence | Change in 1.0.12 |
| --- | --- | --- |
| The original renderer assembled a temporary string with `snprintf` and copied it to the caller. | The shipped package required libc6 and the module imported libc symbols. | The renderer checks the total byte count then writes the final UTF-8 segments directly. |
| Language comparisons were case-sensitive. Region selection searched the entire locale for substrings. | `ZH-TW` fell back to English. `zh-Hans-TW` selected traditional writing despite the explicit simplified script. | Match complete tokens case-insensitively and prefer explicit scripts. |
| The original fixture collection had 72 default-language readings, 80 Traditional Chinese readings and 12 timers. | The other translations and script precedence could change without failing those tests. | Retain all four fixture files and add an independent table with 59 language-tag cases. |
| The previous authority-only command ran zero fixtures in the baseline configuration. | A successful exit provided no extra model evidence. | The replacement runs the regular suite plus an offset sweep that verifies exact nonzero totals. |
| The previous manifest and architecture page still described earlier Common versions. | Their version references disagreed with the gitlink. | Document the existing 1.19.98 pin and link the [historical record](../SOURCE.md). |

The extended language cases are explicit product choices. Their distribution cannot predict how often a user would encounter an affected tag. [Results and scope](COMPARISON.md).
