# Traditional Chinese Double-Hour Clock · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

The twelve Earthly Branches name successive two-hour intervals. Zǐ straddles midnight and Wǔ straddles noon. Half-hour terminology in the context of a double hour refers here to one of its two complete civil hours. A calendar’s day rollover is a separate choice.

Let h be the local civil hour. The branch index is floor(((h+1) mod 24)/2). Odd h gives the first half and even h the second. The left boundary of index b is (2b−1) mod 24 hours. Fine mode changes at every local hour. Coarse mode changes only at odd hours. For coarse timing apply the two-hour grid to P shifted forward by one hour.
