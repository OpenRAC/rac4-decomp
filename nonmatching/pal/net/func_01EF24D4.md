# func_01EF24D4 PAL follow-up

Investigation verdict: SIZE ours 176 / disc 180.

Best typed draft the selected variant, stock SIZE 176/180. It uses NetworkStringPair and the existing allocator prototypes, derives the two correctly typed pointer members from the current pair, forwards both owned strings without dereferencing their bytes, and reloads the list count after the second release. Its larger frame and independent member-address calculation remain unmatched: retail saves s0 through s5 and derives each member from the index displacement, whereas p3 saves s0 through s4 and forms the second address as the first plus 4. Branch-likely and stack scheduling also differ. p8 reaches 180 bytes but differs by 122 bytes across 44 words and adds a second shift, so retain p3.

Both PAL callers supply a nonnull list on paths examined (01EEA104 checks the configured list pointer; 01EF2244 passes the list it just traversed). 01EF235C establishes the two-pointer member layout and increments the count at 0x400. No creating path was shown to enforce count <= 128. A future exact landing needs that invariant and should share the list declaration with producer and count accessor in addition to the already shared pair, rather than keep duplicate private aggregate types.

Reproduce the archived C draft from the clone root.

```sh
python3 tools/check_func.py --version pal func_01EF24D4 nonmatching/pal/net/func_01EF24D4.c --diff
```
