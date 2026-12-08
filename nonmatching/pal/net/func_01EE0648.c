/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss.
 * Stock verdict: BYTES 128/820 (64 words differ).
 *
 * Best p4.c, EE296 -O2 -G0, BYTES 128/820 (64 words differ), 10 trials. The 96-byte stack contexts are initialized from caller state at +0x1B0 and +0x150 before use. The two finalizers write 16 and 20 bytes respectively. Both mapped callers pass a writable 0x24-byte result; the native size check follows the writes, so capacity is a diagnostic argument and the writable extent remains a caller precondition.
 *
 * The byte-aligned 0x60 aggregate assigned to a suitably aligned union recovers both compiler-generated aligned and unaligned copy loops. Using the first context's start address as the previous context's endpoint restores the whole loop geometry. The compiler holds the parent pointer in t0 before the first call, whereas PAL saves it in s0, moving the first digest update and the key calculation around +0x104. The second copy exchanges source and destination cursor registers, and the long-word source register differs. p4, p7, p9 and p10 produce identical function bytes despite the different source spellings and profile. The alternative array view and adjacent -falign-jumps=1 profile produce 816 bytes. -fno-gcse produces 812 bytes, and -fno-schedule-insns2 produces BYTES 162/820.
 *
 * The native main placement is the only one checked. proof.json records all 19 call targets in order and the moved first update. Stock positional relocation audit 18/29, 0 unresolved. With six proposed PAL data rows installed only in the scratch checker, 28/29 positions agree; the only outstanding position is the moved update. The branch labels, pad buffers, assertion file and assertion expression take the observed +0x80 addresses. The nearby matched 01EE03B8 and 01EE05B8 corroborate the assertion file, and 01EE0980 uses the same pad buffer identities. The remaining labels and expression still need independent canonical identity verification. No relocation rows were changed.
 *
 * A later exact candidate should establish a common 0x60 digest storage contract across the update/finalize declarations and preserve the original caller ABI. The existing provider files use private record views with the same observed field positions and different extents. A new copy hypothesis must preserve the early saved parent pointer and avoid relying on hardcoded addresses or stronger source alignment.
 *
 * Reproduce from the clone root.
 * python3 tools/check_func.py --version pal func_01EE0648 nonmatching/pal/net/func_01EE0648.c --diff
 */
#include "common.h"

typedef struct {
    u8 bytes[0x60];
} Type1;

typedef union {
    Type1 storage;
    u64 alignment;
    s32 words[24];
} Type2;

extern void func_01EB1C20(s32 *);
extern void func_01EB1C60(void *, u8 *, u32);
extern void func_01EB1DC0(u8 *, void *);
extern void func_01EAE980(void *);
extern void func_01EAEA48(u8 *, u8 *, u32);
extern void func_01EAEBE0(u8 *, u8 *, u32);
extern void func_0011EAA0(char *, s32, char *);

extern u8 D_00199EA0[];
extern u8 D_00199EA8[];
extern u8 D_00199EB0[];
extern u8 D_00199EE0[];
extern char D_00199F28[];
extern char D_0019A350[];

/* Writes the two digest results into the caller's 36-byte output area. */
s32 func_01EE0648(s32 context, s32 direction, void *output, s32 capacity)
{
    Type2 hc0;
    Type2 hc1;
    u8 *record = (u8 *)context;
    u8 *secondEnd = record + 0x1B0;
    u8 *key;
    u8 *out = output;
    u8 *next;
    u8 *tag;
    u32 count;

    hc0.storage = *(Type1 *)secondEnd;
    if (direction != 0) {
        tag = D_00199EA0;
    } else {
        tag = D_00199EA8;
    }
    func_01EB1C60(&hc0, tag, 4);
    key = record + 0xE0;
    func_01EB1C60(&hc0, key, 0x30);
    func_01EB1C60(&hc0, D_00199EB0, 0x30);
    func_01EB1DC0(out, &hc0);
    next = out + 0x10;
    func_01EB1C20(hc0.words);
    func_01EB1C60(&hc0, key, 0x30);
    func_01EB1C60(&hc0, D_00199EE0, 0x30);
    func_01EB1C60(&hc0, out, 0x10);
    func_01EB1DC0(out, &hc0);

    hc1.storage = *(Type1 *)(secondEnd - 0x60);
    if (direction != 0) {
        tag = D_00199EA0;
    } else {
        tag = D_00199EA8;
    }
    func_01EAEA48(hc1.storage.bytes, tag, 4);
    func_01EAEA48(hc1.storage.bytes, key, 0x30);
    func_01EAEA48(hc1.storage.bytes, D_00199EB0, 0x28);
    func_01EAEBE0(hc1.storage.bytes, next, 0x14);
    func_01EAE980(&hc1);
    func_01EAEA48(hc1.storage.bytes, key, 0x30);
    func_01EAEA48(hc1.storage.bytes, D_00199EE0, 0x28);
    func_01EAEA48(hc1.storage.bytes, next, 0x14);
    func_01EAEBE0(hc1.storage.bytes, next, 0x14);
    next += 0x14;

    count = next - out;
    if ((u32)capacity < count) {
        func_0011EAA0(D_00199F28, 0x4A9, D_0019A350);
    }
    return count;
}
