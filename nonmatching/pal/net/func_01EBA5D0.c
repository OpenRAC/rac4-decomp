/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 19/176 (8 words differ).
 * First differing words at +0x64, +0x68, +0x6C, +0x70.
 * Check the packed group pointer and the valid range of both indices before landing.
 * Reproduce with python3 tools/check_func.py --version pal func_01EBA5D0__pal nonmatching/pal/net/func_01EBA5D0.c --diff
 */
#include "common.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 b;
    u8 f3;
} Type1;

extern s32 func_01EBC2E8(void *, void *, u16);

s32 func_01EBA5D0__pal(void *c, u16 slot, void *pkt) {
    u8 *owner = c;
    Type1 packet;
    u8 *entries;
    u8 *entry;
    u32 *table;
    u16 idx;
    u32 i;
    s32 r;

    if (owner == 0) {
        return 2;
    }
    entries = *(u8 **)(owner + 0x188);
    packet = *(Type1 *)pkt;
    idx = *(u16 *)(owner + 0x1A4);
    if (entries != 0) {
        i = packet.b;
        entry = (u8 *)((((i << 1) + i) << 3) + (u32)entries);
        table = *(u32 **)entry;
        if (table[idx] != 0 && table[slot] == 0) {
            table[slot] = *(u32 *)(owner + 0x184) + slot * 0x50;
            *(s32 *)(entry + 0x10) += 1;
            r = func_01EBC2E8(owner, entry, idx);
            if (r != 0) {
                return r;
            }
        }
    }
    return 0;
}
