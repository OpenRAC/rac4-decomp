#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* game: when hero is non-NULL and its byte at 0x558 is 0xFF, returns; otherwise clears eight 0x10-byte entries of `rumble_slots` starting at (index << 7) + 0x70 */
extern u8 rumble_slots[];

/* Clears the used byte of all eight rumble slots in the block of the given hero (block 0 when
   null); does nothing when the hero has no pad. */
void rumble_clear_hero_slots(u8 *hero) {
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
    block = (block << 7) + (s32)rumble_slots;
    slot = (u8 *)block + 0x70;
    i = 7;
    do {
        *slot = 0;
        i -= 1;
        slot -= 0x10;
    } while (i >= 0);
}
