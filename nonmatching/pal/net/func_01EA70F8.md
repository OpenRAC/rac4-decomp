# func_01EA70F8 PAL follow-up

Investigation verdict: BYTES 1/208 (1 words differ).

Retained the selected variant. Stock PAL verdict is BYTES 1/208 (one word) and the scratch proof verifies all four references in main and frontbin: 01EA71C8, 01EA6FD0, 01EA6D50, and canonical 01EA6EC0. The remaining 47 NET copies have the same section bytes as main. The comparison at +0x70 emits bnel instead of retail bne with the same target and zeroing delay slot.

Stopped after the single-case switch (p2), short-circuit call chain (p3), and nested call chain (p6) produced identical complete bodies. Returning the last status directly (p4) gives 212/208. Returning the prior success status on the mode fallback (p5) gives 8 differing bytes, with a different temporary, target, and delay slot. The initial incomplete p1 was never compiled. A source-level status edge that also keeps the other retail branch-likely forms is the remaining match blocker.

p6 uses the tracked NetTransferQueue layout and the three tracked helper prototypes; the canonical 01EA6EC0 queue write uses the same declaration as the landed transfer callers. Mode zero never dereferences scratch; every nonzero mode rejects null scratch; only mode one performs the copy. The count from the queue is initialized via 01EA71C8 and must be within the queue allocation, with at least that many writable, nonoverlapping scratch bytes in copy mode. 01EA70B0 passes queue +0x14 and maps a missing scratch allocation to 0xC9. 01EC57D8, 01EC5888 and 01EC7018 pass the shared scratch allocation word from D_0016954C; 01EC72E0 owns that allocation by size. The raw pointer carries no capacity, so keep this caller precondition explicit. Before landing, unify the tracked address-word declarations in those four callers with the typed queue/mode/scratch signature while preserving the canonical relocation name.

Reproduce the archived C draft from the clone root.

```sh
python3 tools/check_func.py --version pal func_01EA70F8__pal nonmatching/pal/net/func_01EA70F8.c --diff
```
