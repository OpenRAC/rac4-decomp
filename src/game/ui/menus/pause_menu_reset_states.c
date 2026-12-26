#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void fill_words(void *p, s32 v, s32 n);
extern s32 *hero_count_ptr;
extern u8 pause_menu_states_short[];

/* Clears the 0x7E0 bytes at `pause_menu_states_short`, then zeroes the first four words of each 0x1F8-byte record up to the count at `hero_count_ptr`. */
void pause_menu_reset_states(void) {
    u8 *p;
    s32 i;

    fill_words(pause_menu_states_short, 0, 0x7E0);
    i = 0;
    if (*hero_count_ptr > 0) {
        p = pause_menu_states_short;
        do {
            *(s32 *)(p + 0) = 0;
            i++;
            *(s32 *)(p + 4) = 0;
            *(s32 *)(p + 8) = 0;
            *(s32 *)(p + 0xC) = 0;
            p += 0x1F8;
        } while (i < *hero_count_ptr);
    }
}
