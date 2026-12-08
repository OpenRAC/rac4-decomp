# func_01ECDF68 PAL near miss

Best structural draft p2.c, stock SIZE 1016/1000. Reusing the initially allocated record pointer for the four backing allocations brought the result from 1032 to 1016 bytes. p4.c is the variant that additionally bounds the header name before either string helper reads it (1088/1000). The failed p3 invocation is excluded from archive candidates.

Two required bounds remain unproven in retail. The incoming u16 slot at message+0x8 indexes the ownership table before use, while the entry check limits a different argument. After a negative func_01EC9FE8 result, 01ECE02C branches to 01ECE084 with the negative result intact. 01ECE084 shifts it into a table index and 01ECE094 loads from that address. The exact func_01EC9FE8 implementation returns -1 when no usable entry exists; no upstream invariant excluding that result was established. p2 and p4 guard both indexes. Bounded packet/header and segment-copy contracts also need confirmation: the string starts at +0x14 and payload at +0x24, and the callback is installed through table slot +0xB0 at 01ECD16C without a tracked typed provider declaration. The ownership table, packed metadata, and four allocator/free pairs are reconstructed for the observed valid path. The guarded candidates do not claim complete packet validation without a verified message extent and configured region sizes.

Verify the target from the clone root.

```sh
python3 tools/check_func.py --version pal func_01ECDF68 --where
```
