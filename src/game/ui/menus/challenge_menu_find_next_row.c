#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 challenge_menu_find_marked_group(void);
extern s32 func_004C6968(s32 arg0);
extern s32 gui_context_current(void);
extern s32 current_challenge_index;
extern char level_progress_short[];
extern char challenge_menus_short[];
extern char challenge_menu_groups_short[];

/* Returns the index of the row for the challenge to do next, or -1: `current_challenge_index`'s challenge, or
   the first incomplete one of its set when func_004C6968 is nonzero. */
s32 challenge_menu_find_next_row(void) {
    char *var_a3;
    char *temp_v1;
    char *temp_s2;
    char *var_v0;
    char *temp_v1_3;
    u8 *temp_v0_3;
    s32 temp_a0_2;
    s32 temp_s0;
    s32 temp_s1;
    s32 idx;
    s32 var_a0;
    s32 i;
    s32 var_s3;
    s32 var_s4;
    s32 var_t0;

    var_s3 = -1;
    var_s4 = -1;
    temp_s2 = (gui_context_current() * 0xB30) + challenge_menus_short;
    temp_s1 = challenge_menu_find_marked_group();
    temp_s0 = current_challenge_index;
    if (func_004C6968(temp_s0) != 0) {
        var_a3 = temp_s2 + 0xAB4;
        temp_v1 = challenge_menu_groups_short + temp_s1 * 0x34;
        var_t0 = 1;
        for (i = 0; i < *(s32 *)(temp_v1 + 4); i++) {
            if (var_t0 != 0) {
                temp_a0_2 = ((s32 *)(temp_v1 + 8))[i];
                temp_v0_3 = level_progress_short + temp_a0_2 * 0xC;
                if (temp_v0_3[9] == 0) {
                    var_s4 = temp_a0_2;
                    var_t0 = 0;
                }
            }
        }
    } else {
        var_s4 = temp_s0;
        var_a3 = temp_s2 + 0xAB4;
    }
    for (var_a0 = 0; var_a0 < *(s32 *)(var_a3 + 0x50); var_a0++) {
        if (var_s3 == -1) {
            idx = var_a0;
            if (idx < 0) {
                idx = *(s32 *)(var_a3 + 0x54);
            }
            if (idx < 0) {
                var_v0 = NULL;
            } else {
                var_v0 = *(char **)(var_a3 + 0x34) + idx * 0x18;
            }
            temp_v1_3 = *(char **)(var_v0 + 8);
            if (*(s32 *)(temp_v1_3 + 8) != 1) {
                var_s3 = ((*(s32 *)(temp_v1_3 + 4) ^ var_s4) == 0) ? var_a0 : var_s3;
            }
        }
    }
    return var_s3;
}
