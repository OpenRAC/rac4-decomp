#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void fill_words(void *p, s32 v, s32 n);
extern u8 D_0030A160[];
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s8 D_003D93D4[];

/* Registers the 0x40-byte block D_0030A160 with `fill_words`, then clears the flag byte D_003D93D4 if either setup flag `is_online_game` or D_0021EDD8 is set. */
void func_004B7D10(void) {
    fill_words(D_0030A160, 0, 0x40);
    if (is_online_game != 0 || D_0021EDD8 != 0) {
        D_003D93D4[0] = 0;
    }
}
