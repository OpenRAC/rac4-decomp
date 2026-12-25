#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_2F3408_[];
#define D_2F3408 (D_2F3408_[0])

/* Clears the ranked entry list and marks all ten entries unused with id -1. */
void func_00498D18(void) {
    s32 *entry_id;
    s32 count;

    fill_words(&D_2F3408, 0, 0xC4);
    entry_id = (s32 *)((unsigned char *)&D_2F3408 + 0x78);
    count = 9;
    do {
        *entry_id = -1;
        count -= 1;
        entry_id = (s32 *)((unsigned char *)entry_id - 0xC);
    } while (count >= 0);
}
