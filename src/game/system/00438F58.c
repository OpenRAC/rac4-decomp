#include "common.h"

extern u8 D_003D6458[];

/* Clears the used flag and the halfword at offset 6 of the eight 16-byte entries of a block chosen by the argument's indices (block 0 when the argument is NULL). */
void func_00438F58(s32 unused, void *hero) {
    s32 block = 0;
    s32 i;
    u8 *slot;

    if (hero != NULL) {
        u8 t = ((u8 *)hero)[0x558];
        if (t == 0xFF) {
            return;
        }
        block = ((u8 *)hero)[0x54C] * 4 + t;
    }
    i = 7;
    slot = D_003D6458 + (block << 7);
    do {
        i -= 1;
        if (slot[1] != 0) {
            slot[1] = 0;
            *(s16 *)(slot + 6) = 0;
        }
        slot += 0x10;
    } while (i >= 0);
}
