# libgcc

Retail links GCC's runtime library (`libgcc.a`) into `core_text` at
0x12EE30-0x131958. Those functions were not written for the game: they are
GCC's own sources built by Sony's EE toolchain, so they are rebuilt here from
GCC's sources rather than decompiled. Built the same way as in
[rac1-decomp](https://github.com/OpenRAC/rac1-decomp), whose notes and
modified-in-place files these are taken from.

- Compiler: **Sony's `2.9-ee-991111-01`** (`@ee29-01` in `tools/cc.sh`, see
  `docs/build/toolchain.md`) through its **driver** (`-O2 -G2 -S`, never `cc1`
  directly: the driver passes the target predefines that `longlong.h` selects
  its MIPS primitives from), then assembled by the SN driver.
  `tools/build_libgcc.sh`.
- One object per `L_*` module, plus two whole-file soft-float objects
  (`dp-bit.o`, and `fp-bit.o` with `-DFLOAT`) built with
  `-DFLOAT_BIT_ORDER_MISMATCH -DNO_DENORMALS -DUS_SOFTWARE_GOFAST`.
- `tools/map_libgcc.py` pairs each compiled function with its retail address
  (`config/libgcc.tsv`); `tools/audit_matches.py` checks the bytes. Retail's
  linker dead-stripped what the game never calls, so functions are compared
  one by one, not as whole objects.

The compiler's revision matters: `2.9-ee-991111`, without the `-01`, gives the
same code for all the other functions but not for the 64-bit divisions.
`__moddi3` and `__umoddi3` come out 7 and 2 words different, `__udivdi3` 12
bytes shorter. With `2.9-ee-991111-01` the unchanged sources give the retail
code of all of them. `-G0` and `-G2` make no difference.

Sony's prebuilt `libgcc.a` (in every `sn-prodg-24` and `sn-prodg-3.01` EE
compiler directory except 2.96-ee, which differs) has the same code for the
three divisions as retail. The archive is a reference, never a substitute.

The loader links the same library a second time, at 0x802640-0x804FD0: 26 functions, all of them in these
objects (`config/loader_libgcc.tsv`), `__do_global_ctors` included.

Status: 27 of the 36 entries of the function list in the range are rebuilt
here, among them every 64-bit integer routine. The other nine are not from
these two source files (padding between objects, two empty functions, the start
code after the library), or are listed together with such padding.

## Sources (GPL v2 with the libgcc linking exception, see each file's header)

| file | origin |
|---|---|
| `libgcc2.c`, `gbl-ctors.h`, `longlong.h` | GCC trunk at `31cf01446d` (1999-09-09) |
| `fp-bit.c` | GCC 2.95.3 release, with the two changes marked in place |
| `include/` | stand-ins for build-tree headers |
