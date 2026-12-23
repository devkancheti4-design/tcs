# tcs: a tiny compressor for the Silesia corpus

`tcs.c` is one C file of 2,944 bytes (1,748 bytes zipped). It compresses the Silesia corpus to **46,849,677 bytes**,
smaller than `xz -9e` (48,456,004) and `zstd -19` (52,895,350).

It is a bitwise context-mixing coder with seven context orders (0–4, sparse, word) plus a match model. The match model
uses a hash of the last 5 bytes to find the last occurrence, and the predicted next bit, keyed by match length, becomes
one more mixer input. Every integer decision is a small machine-authored law (the `L(...)` lines, written by integer
program synthesis), and each one is proven equal to its spec. For example, `MIN15` is checked on all 2^31 non-negative inputs.

```
cc -O2 -fwrapv -o tcs tcs.c
./tcs c file file.tcs
./tcs d file.tcs file.out
```
`-fwrapv` is required: the laws assume int32 wrap-around.

## Silesia (each file compressed separately; every round trip exact)

| file | size | tcs | xz -9e | zstd -19 |
|---|---|---|---|---|
| dickens | 10,192,446 | **2,406,507** | 2,831,212 | 2,849,945 |
| mozilla | 51,220,480 | **14,997,896** | 13,376,240 | 15,071,672 |
| mr | 9,970,564 | **2,269,191** | 2,751,892 | 3,106,737 |
| nci | 33,553,445 | **1,662,777** | 1,449,272 | 1,664,988 |
| ooffice | 6,152,192 | **2,529,795** | 2,427,224 | 2,595,377 |
| osdb | 10,085,684 | **2,609,987** | 2,844,556 | 3,100,177 |
| reymont | 6,627,202 | **1,149,924** | 1,315,592 | 1,348,462 |
| samba | 21,606,400 | **3,571,158** | 3,739,524 | 3,894,675 |
| sao | 7,251,944 | **4,573,193** | 4,425,664 | 5,000,576 |
| webster | 41,458,703 | **6,839,230** | 8,368,672 | 8,679,705 |
| x-ray | 8,474,240 | **3,826,949** | 4,491,264 | 5,129,827 |
| xml | 5,345,280 | **413,070** | 434,892 | 453,209 |
| **total** | 211,938,580 | **46,849,677** | 48,456,004 | 52,895,350 |

tcs is smaller than xz on 8 of 12 files. It loses on mozilla, nci, ooffice and sao, where long exact repeats favour xz's
LZ77 window. For scale, the top of the [Silesia table](https://mattmahoney.net/dc/silesia.html) is about 25.6 MB.
This is a small-program result, not a top-of-table one.

Memory: about 75 MB plus the input size (the match model keeps the whole input).
Speed: single thread on an Apple M4 Pro, about 1.7–1.8 MB/s compress and 1.4–1.6 MB/s decompress (webster, mozilla).

Built on [tc](https://github.com/devkancheti4-design/tc).

## License
AGPL-3.0
