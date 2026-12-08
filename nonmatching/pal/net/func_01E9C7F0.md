# func_01E9C7F0 PAL near miss

Stopped at 8 checks, with 7 compiled objects. The best byte candidate is p5.c, BYTES 370/672 (120 words differ). p4 produces the same verdict, but p5 separates the transfer handle from the queued receive entry and simplifies the corresponding pointer types. p8 adds more conservative span guards and yields SIZE 684/672. The queue record and caller-provided output extents still require producer-to-consumer verification. No exact or relocation approval is claimed.

The two-span cursor consumes a bounded prefix, copies a second span when necessary, and either advances the queued node or clears the inline receive header. A drained inline queue sends request 14 using the existing empty NetTransferList protocol. Separate typed entry and handle views agree with the 01E9CC80 and 01E9C678 drafts. Using the named completion flag and explicit node selection recovers the overall size with p4/p5. The remaining shift starts at the saved destination register at 0x14 and the loop-entry branch at 0x3C. The live span setup at 0x48-0xA8 and second-copy block at 0xE8-0x130 remain scheduled differently. The neighboring -fno-gcse -fno-strict-aliasing profile gives the same function size and a slightly worse byte distance.

The registered read wrapper at 01EB57B0 establishes a seven-argument ABI and caps the requested count at 4096. The completion helper at 01E9B700 has an existing one-argument C definition, while all six direct PAL call sites stage three registers. The retained prototype records the observed call ABI. Its provider declaration and definition must be reconciled before landing an exact caller. The completion context uses canonical D_00167EF4, whose PAL load is 0x00167F74. Future relocation approval must use an evidenced program row. The main and frontbin were not independently audited because no candidate matched.

Verify the target from the clone root.

```sh
python3 tools/check_func.py --version pal func_01E9C7F0 --where
```
