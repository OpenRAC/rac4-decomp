# func_01EEBEA4 PAL near miss

Stopped at 8 wrapper attempts. Best size result is p8.c with SIZE ours 968 / disc 956. p2.c used the existing NET -Os profile and returned 972 / 956. Selecting one format per switch before calling the formatter produced 856 and 744 byte bodies. Splitting the second length into its own result produced 1092 bytes at -Os and 1104 at -O2. The compiler rejected the jump-table flag in p1.

The function records the old event text at offset 0, stores the caller's new state at object offset 4 and records the new event text at offset 64. Both switch paths cover 0 through 13, the maximum signed 32-bit value and default. The 16 old and 16 new strings in the PAL resident core.rdata each terminate and have no formatter directives. Their longest payloads are 45 and 42 bytes, so each output including its terminator fits its 64-byte region. Independently checked that main and frontbin have identical 956-byte NET bodies. Frontbin has no separate core.rdata.

The candidate uses one provisional PAL-address label for each format. These objects need canonical symbol identities and relocation rows before integration. The filename already has the canonical name D_0019B870 in related callers. Some existing callers declare the event setter as s32 and return the residual register, while other callers declare void. Retail's normal epilogue leaves the bounds comparison in the return register, with the diagnostic path clobbering it. Reconcile return semantics and object-pointer declarations across all callers before admitting an exact result. The remaining machine-code problem is the switch case scheduling and common formatter argument setup.

Reproduce from the clone root with python tools/check_func.py --version pal func_01EEBEA4 p8.c --diff.

Verify the target from the clone root.

```sh
python3 tools/check_func.py --version pal func_01EEBEA4 --where
```
