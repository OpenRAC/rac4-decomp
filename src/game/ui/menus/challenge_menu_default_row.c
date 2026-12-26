#include "common.h"
#include "names/game.h"

extern s32 challenge_menu_is_group_completed(void);
extern s32 challenge_menu_find_next_row(void);
extern s32 challenge_menu_find_current_row(void);
extern s32 challenge_menu_find_incomplete_row(void);
extern s32 challenge_menu_find_new_row(void);

/* Returns the row to select first: the row of the current challenge if listed, else one chosen
   by the other row searches, or 0. */
s32 challenge_menu_default_row(void) {
    s32 row;

    row = challenge_menu_find_current_row();
    if (row == -1) {
        if (challenge_menu_is_group_completed() != 0) {
            row = challenge_menu_find_incomplete_row();
            if (row == -1) {
                row = challenge_menu_find_new_row();
            }
        } else {
            row = challenge_menu_find_next_row();
        }
    }
    return (row == -1) ? 0 : row;
}
