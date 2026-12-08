# func_01EA6EC0 PAL follow-up

The archived C retains its original BYTES 4/272 verdict. The machine match below belongs to the investigation candidate only.

Stock PAL result for the investigation candidate is MATCH, 272 bytes, using the landed NetTransferQueue and the actual func_01EA7248(NetTransferQueue *, s32 *) interface. The scratch audit checks main, frontbin, and the 47 numbered PAL levels. All 49 NET section hashes agree, each function body matches, and all 196 relocations (one 01EA7248 and three 0011A370 references per physical copy) resolve without mismatches. No new data mapping is needed by the candidate itself.

The successful append body is nested under the positive unsigned capacity check, with result 0xC8 assigned in the else arm. This gives retail's v0 use for the load/compare/branch at +0x50..+0x58; the early-return shape used v1. The routine requires initialized ring state with 0 <= f4 <= f8 and 0 <= fC <= f8, a valid backing allocation of f8 bytes, and size readable bytes at data when copying. On success fC + size is bounded by f8; the first segment uses f8 - f4, and the second segment starts at the backing address. Null queue/data and zero size retain retail result 2.

Integration is held and must not be landed with this candidate. 01ECB988 and PAL 01ECEB10 already pass the three typed arguments; switching them to the shared prototype preserves baseline code. Tracked 01EF55DC has a one-argument declaration for the call and relies on incidental register forwarding. Retail 01EF5604 passes the original a1 pointer and a2 count uninterrupted. A typed append call with the tracked caller's s64 incoming count requires explicit conversion and adds dsll32/dsra32, making its body 300 bytes versus the 292-byte baseline. The staged alternate gives 01EF55DC an s32 input count and keeps its output s64*, reproducing its baseline bytes and ordered relocation tuples. That alternate changes the reconstructed declaration of an indirect entry, so it remains a proposal and has not been accepted for landing.

Width evidence for future closure: PAL virtual table entry 00170064 contains 01EF55DC. Interpreting its table base as 00170038 puts it in slot 0x2C, with the expected neighboring 01EF5388 setup, 01EF5548 status and 01EF5700 read members at 0x24, 0x28 and 0x30. 01EEAB08 calls object+8 slot 0x2C at 01EEAC18, loads a2 with lw from sp+0x14 and rejects nonpositive lengths, and passes an eight-byte output slot at sp+0x18. 01EEBB48 is independent corroboration, using the same virtual slot at 01EEBBF8 with a2 loaded by lw from sp+0x1C14 and stack output in a3. This supports a 32-bit input count and a wider output. The concrete vtable installation chain was not established here. 01EF55DC's existing diagnostic string also needs legacy PAL binding D_0019C8C0 -> 0019C940 if that existing function is audited; it is unrelated to the new append body.

Reproduce the retained C draft from the clone root.

```sh
python3 tools/check_func.py --version pal func_01EA6EC0__pal nonmatching/pal/net/func_01EA6EC0.c --diff
```
