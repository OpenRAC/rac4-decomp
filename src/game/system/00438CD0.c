#include "common.h"

/* game: when hero is non-NULL and its byte at 0x558 is 0xFF, returns; otherwise clears eight 0x10-byte entries of D_003D6458 starting at (index << 7) + 0x70 */
extern u8 D_003D6458[];

/* Clears the used byte of all eight rumble slots in the block of the given hero (block 0 when
   null); does nothing when the hero has no pad. */
void func_00438CD0(u8 *hero) {
    s32 block;
    s32 i;
    u8 *slot;
    u8 temp;

    block = 0;
    if (hero != NULL) {
        temp = hero[0x558];
        if (temp == 0xFF) {
            return;
        }
        block = hero[0x54C] * 4 + temp;
    }
    block = (block << 7) + (s32)D_003D6458;
    slot = (u8 *)block + 0x70;
    i = 7;
    do {
        *slot = 0;
        i -= 1;
        slot -= 0x10;
    } while (i >= 0);
}
