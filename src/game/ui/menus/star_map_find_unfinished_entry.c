#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 level_count_completed_optional_challenges(s32 arg0);
extern s32 level_count_optional_challenges(s32 arg0);
extern s32 challenge_set_count_completed(u32 arg0);
extern s32 challenge_set_size(u32 value);
extern s32 gui_context_current(void);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern u8 star_map_menus_short[];

/* Return the first entry of the selected table whose two values are out of order, or -1. */
s32 star_map_find_unfinished_entry(void)
{
    u8 *menu;
    u8 *t;
    u8 *tbl;
    u8 *ent;
    u8 *el;
    s32 found;
    s32 first;
    s32 i;
    s32 k;
    s32 c;
    s32 s0;
    s32 s1;

    i = 0;
    first = 1;
    found = -1;
    menu = star_map_menus_short + gui_context_current() * 0x258;
    tbl = menu + 0x1EC;
    if (*(s32 *)(tbl + 0x50) > 0) {
        do {
            t = menu + 0x1EC;
            k = i;
            if (k < 0) {
                k = *(s32 *)(t + 0x54);
            }
            if (k < 0) {
                ent = 0;
            } else {
                k *= 0x18;
                ent = *(u8 **)(t + 0x34) + k;
            }
            el = *(u8 **)(ent + 8);
            if (*el == 0) {
                s0 = *(s32 *)(el + 4);
                if (*(s32 *)(el + 8) == 0) {
                    if (is_online_game == 0 && D_0021EDD8 == 1) {
                        s0 += 0x14;
                    }
                    s1 = level_count_optional_challenges(s0);
                    c = level_count_completed_optional_challenges(s0) < s1;
                } else {
                    s1 = challenge_set_size(s0);
                    c = challenge_set_count_completed(s0) < s1;
                }
                if (c && first) {
                    found = i;
                    first = 0;
                }
            }
            i++;
        } while (i < *(s32 *)(t + 0x50));
    }
    return found;
}
