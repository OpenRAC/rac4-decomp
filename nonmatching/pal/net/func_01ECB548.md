# func_01ECB548 PAL near miss

The selected investigation keeps the deliberate header initialization. A shareable C draft needs proved callback and layout table bounds, a bounded name and source span contract, and nonnegative block size products.

Best retained p8.c, EE296 -O2 -G0, SIZE ours 1076 / disc 1088 after eight attempts. The numerically closest p7 is 1084 but aggregate header initialization generates an unresolved implicit memset. p8 clears the transmitted header explicitly with the canonical byte-fill helper and initializes the response status before 01EA1270 can inspect it. The extra clear is a deliberate near-C difference; removing it would leave transmitted header bytes indeterminate. The explicit-null layout base and table, bounded slot and callback indices, 15-byte NUL-terminated name, entry strides, nonnegative size products, source spans and reply array capacity require valid registered inputs.

Both actual call sites disagree on the published prototype. 01EC96C0 consumes an s32 result while 01ECC808 declares void and ignores it. The draft uses the consumed s32 result and typed request. The registry evidence in 01ECFB68 proves an eight-byte callback entry, and 01ECB358 corroborates the local callback record and stored context. The callback provider's consumed signature remains provisional: native preloads a1 and also stores it at callback payload +0x5C. A future exact claim requires corroborating the provider, not relying on register population alone. The layout->inputs word is an offset relative to the input base; it is not itself a pointer.

proof.json verifies all 49 physical copies are identical. Stock positional references 3/23, zero unresolved for p8; temporary registry and packet-address rows do not improve that count. Native direct call order is preserved around the extra header clear. The provisional global buffer identity D_001B6E58 and registry D_001B7258 need independent current binding evidence. The prologue, callback publication, first loop exit, and reply cases remain scheduled differently.

Verify the target from the clone root.

```sh
python3 tools/check_func.py --version pal func_01ECB548 --where
```
