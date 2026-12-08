/*
 * PAL SCES_532.85 near miss.
 * Stock verdict: BYTES 12/88 (5 words differ).
 *
 * Best candidate: p5.c, BYTES 12/88 (5 words), default PAL profile. Eight variants used. The guarded do-while with a typed 0x27E40-byte entry preserves the two independent loads of the entries pointer, stride, signed test, and exact loop body. Retail stores pending before initializing the loop index, stores the pixel address and entries pointer afterward, and completes the cursor store before the branch. GCC instead moves the pixel and entries stores forward and fills the BLEZ delay with the cursor store. The retail branch delay contains the stride LUI. Both individual scheduling switches, the combined profile, no cross-block scheduling, and moving the pending store to the end failed to yield the retail setup.
 *
 * The caller at PAL 004F05B4 passes the descriptor, an address word formed with the 0x20000000 address-space bit, the entry allocation, and count 2. PAL 004EFEF8 allocates the descriptor at 0x14 bytes and the entries at 0x4FC80 bytes, covering two complete entries. A positive count requires that many initialized-storage entries; the scalar loop counter remains signed. The tracked PAL 004F2F08 uses the same offsets through its private Video view. If landing later, reconcile that view with any shared descriptor declaration rather than introducing a second public one.
 *
 * The 88 retail bytes are identical in main, frontbin, and all 14 level placements. Their SHA-256 prefix is a8051a52f0517416. The body makes no calls and uses no global or relocation targets. This is a near result; a fresh approach should address the prologue scheduling without changing the indexed stores or using an artificial dependency.
 *
 * Reproduce from the clone root.
 * python3 tools/check_func.py --version pal func_004F32D0 nonmatching/pal/game/func_004F32D0.c --diff
 */
#include "common.h"

typedef struct {
    s32 state;
    s32 index;
    u8 payload[0x27E40 - 8];
} Entry;

typedef struct {
    u32 pixelAddress;
    Entry *entries;
    s32 cursor;
    s32 pending;
    s32 count;
} Descriptor;

/* Initialize the video packet descriptor and index its backing entries. */
void func_004F32D0(Descriptor *out, u32 pixelAddress, Entry *entries, s32 count)
{
    s32 i = 0;

    out->pending = 0;
    out->pixelAddress = pixelAddress;
    out->entries = entries;
    out->count = count;
    out->cursor = 0;

    if (count <= 0) return;
    do {
        out->entries[i].state = 0;
        out->entries[i].index = i;
    } while (++i < count);
}
