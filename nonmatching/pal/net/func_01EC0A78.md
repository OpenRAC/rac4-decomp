# func_01EC0A78 PAL near miss

Best: p4.c, SIZE 804/832. The aggregate header form reproduces the 0x90-byte frame and stores at 0x50, 0x52 and 0x54. At 0x40 it swaps the two byte temporaries, and it computes the payload pointer in the copy-call delay slot instead of before the length comparison. It adds a minimum-length check after the copy and omits the retail embedded-pointer wraparound comparison. The state bounds and common-return paths also schedule differently. p1.c was 788 bytes; p2.c was 776; p3.c was a failed scratch edit corrected by p4.c. The last two wrapper calls overlapped in the slot queue and were both logged as run 3; four invocations occurred, three of which emitted objects.

Safety wall: the caller at 01EC0628 bounds the frame extent before dispatch, but no ten-byte payload minimum was established. Retail copies only the declared length and can then read offsets 4, 5 and 8-9 from the automatic buffer. The candidate rejects lengths below ten. A caller invariant proving initialized fields on every path is required for a faithful defined reconstruction.

Contracts: the callback publisher at 01EB2CD0 proves canonical D_001681A0 -> PAL 00168220, with 01EB3838 at slot 0x34 and 01EB36A0 at slot 0x2C. The setter at 01EBD5B8 proves D_00169530 -> PAL 001695B0. The return value from 01EC1DB8 is consumed in retail, consistent with its tail jump to status-returning 01EBD678. Its tracked void declaration needs a shared correction before integration. No byte match or relocation audit.

The guard covers reads from the local copy. The draft still relies on the enclosing frame extent and a disputed callee signature. Preserve the investigation as notes until those contracts are resolved.

Verify the target from the clone root.

```sh
python3 tools/check_func.py --version pal func_01EC0A78 --where
```
