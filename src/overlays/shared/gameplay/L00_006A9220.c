#include "common.h"
#include "names/resident_data.h"

extern s32 *hero_count_ptr;
extern u8 *match_setup;
extern s32 D_00172170[];
extern s32 D_004B4A80[];

/* Looks up the value in D_004B4A80 for the player's byte at +0xF0 of the match data (probably a
   skin id). With two or more in `hero_count_ptr`, or a player on another team than D_00172170, returns
   that value plus 1 (index 20 and up) or plus 100. */
s32 func_L00_006A9220(s32 player_index) {
    s32 alternate = 0;
    s32 choice;

    if (*hero_count_ptr >= 2 || (match_setup + player_index)[0x104] != D_00172170[0]) {
        alternate = 1;
    }
    choice = (match_setup + player_index)[0xF0];
    if (choice < 0) {
        choice = 0;
    }
    if (alternate) {
        if (choice >= 20) {
            return D_004B4A80[choice] + 1;
        }
        return D_004B4A80[choice] + 100;
    }
    return D_004B4A80[choice];
}
