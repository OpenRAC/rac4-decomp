# func_01EFA964 PAL follow-up

Investigation verdict: SIZE ours 192 / disc 200.

Stopped at 8 checks, with 6 compiled variants. The best faithful source is the selected variant, SIZE 192/200. It reuses NetTextContext and NetTextLine, forms the next row from the current row, and copies the low halfword's object representation directly into the next row with __builtin_memcpy. This produces the retail lhu/sh without an incompatible pointer cast or an intermediate stack slot. The temporary-copy version p1 adds a stack store and grows to 220 bytes. Scratch union trials p4/p5 fail because the legacy compiler relocates its input source away from the adjacent header. The expanded-header p7 trial is 192 bytes; the separate row-offset and shared-result p8 trial is also 192 bytes.

The retail prologue computes the row offset and successor index before the capacity branch, while p6 postpones the offset. Retail uses two independent row bases at 0x44 and 0x54 and a shared return beginning at 0xC0. p6 shares one row-base computation and emits separate success and failure returns. A later source formulation needs to recover the two address live ranges and their early setup without an incompatible typed alias.

The constructor 01EF9350 allocates 12 * (line capacity + 1) bytes for the rows. 01EF9D10 initializes the sentinel row, and 01EFB38C resets the current row to zero. Consequently the capacity guard covers the following row write under the observed nonnegative row invariant. The constructor also allocates the text pointer's fB8 bytes after accounting for the terminator. The known parser caller passes the same text pointer from 01EFB300 and its scanner checks the last valid index. The scanner loads before its termination check, so validating every incoming and updated index through that parser path remains necessary before landing a match. No placement audit was promoted because no candidate matched.

Locate the PAL routine from the clone root.

```sh
python3 tools/check_func.py --version pal func_01EFA964__pal --where
```
