# func_L00_0059FAC8 PAL near miss

Verdict: WALL, zero compiled variants. PAL level 00 at 0059FAC8 starts by zeroing a 16-word table and initializes four sets of state. The body uses pextlw at 0059FB5C and 0059FB68 and pcpyld at 0059FB6C to pack (0, 0, 1.0f, 1.0f) for three 128-bit stores. It also uses por at 0059FB70 and two mtlo/madd sequences. The allowed vu0.h helpers do not cover the packing operations. The packet's small stack record and 0x14-byte sentinel description do not match this body's instructions.

Stop under the queue's unsupported-MMI rule. Resuming requires supported packing operations with evidence from the original compiler or explicit authorization for the module's actual source-level vector idiom. No candidate or relocation proof.

The [packing probe summary](../packing-probes/README.md) records twelve independent-source checks of that lowering.

Verify the target from the clone root.

```sh
python3 tools/check_func.py --version pal func_L00_0059FAC8 --where
```
