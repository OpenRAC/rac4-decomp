#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_30B358_[];
#define D_30B358 (D_30B358_[0])

/* Zeroes the first 0x258-byte menu record at D_0030B358. */
void destination_menu_clear_state(void) {
    fill_words(&D_30B358, 0, 0x258);
}
