# Reading the double-hour clock

The clock follows the local civil day. Each interval includes its start and ends just before the next listed start. Midnight falls inside Zǐ. Historical solar reconstructions, alternative day origins and the separate hundred-kè model fall outside this clock's scope.

| Branch | Character | First hour begins | Second hour begins |
| --- | --- | --- | --- |
| Zǐ | 子 | 23:00 | 00:00 |
| Chǒu | 丑 | 01:00 | 02:00 |
| Yín | 寅 | 03:00 | 04:00 |
| Mǎo | 卯 | 05:00 | 06:00 |
| Chén | 辰 | 07:00 | 08:00 |
| Sì | 巳 | 09:00 | 10:00 |
| Wǔ | 午 | 11:00 | 12:00 |
| Wèi | 未 | 13:00 | 14:00 |
| Shēn | 申 | 15:00 | 16:00 |
| Yǒu | 酉 | 17:00 | 18:00 |
| Xū | 戌 | 19:00 | 20:00 |
| Hài | 亥 | 21:00 | 22:00 |

## Input and rounding

The host passes signed 64-bit Unix microseconds and a signed 32-bit UTC offset in seconds. Common reduces the inputs to a non-negative civil phase within a day. The provider takes the whole civil hour `h`. Its branch index is `floor((h + 1) / 2)` with 12 wrapped to zero. An odd hour starts a branch and an even hour completes it. Many instants share one reading, so there is no unique inverse.

In fine mode, the boundary is hour `h + 1`. Whole-branch mode adds one more hour whenever `h` is odd. Hour 25 represents 01:00 tomorrow. If `b` denotes that boundary in milliseconds and `p` the local phase in microseconds, the delay is `b − floor(p / 1000)`. This rounds upward exactly once and stays in the range 1 to 7,200,000 ms. The finer mode has a maximum of 3,600,000 ms.

At 23:59:59.999999 the whole branch has 3,600,000,001 microseconds remaining. Its timer returns 3,600,001 ms. Fine mode returns 1 ms. The application must refresh on an offset or wall-clock change because a single offset cannot describe future daylight-saving transitions.

## Language and layout

Chinese uses branch characters with 时 or 時. Japanese uses the same branch characters with 時. Fine mode uses 初 or 正. German, English, Spanish, French, Italian, Portuguese and Russian use tone-marked pinyin with translated labels. Unsupported primary languages use English. The vertical layout always puts the branch on the first line.

Tag matching is ASCII case-insensitive with complete two-letter language tokens. An explicit Chinese `Hans` or `Hant` script wins over a region. Otherwise TW, HK and MO select traditional characters. Other regions default to simplified. The clock recognises a POSIX script modifier such as `zh_CN.UTF-8@Hant`. It does not search private extensions or arbitrary substrings for region codes. See the [literal reference readings](../tests/labels.tsv).

## Evidence

The project defines this convention in the [original guide](https://github.com/Infiltrator-Projects/Clock-Chinese-Time/blob/44f34318e9dd5aa3dd36ef98f1ecec146a4da034/docs/GUIDE.json). The retained regression data and independent 24-hour table exercise that convention. These checks establish behaviour within the selected model. Historical practice may differ by era and locality.
