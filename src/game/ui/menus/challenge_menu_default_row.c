#include "common.h"
#include "names/game.h"

extern s32 func_004C67D8(void);
extern s32 func_004C6970(void);
extern s32 challenge_menu_find_current_row(void);
extern s32 func_004C6BA0(void);
extern s32 func_004C6CC0(void);

/* Returns the row to select first: the row of the current challenge if listed, else one chosen
   by the other row searches, or 0. */
s32 challenge_menu_default_row(void) {
    s32 row;

    row = challenge_menu_find_current_row();
    if (row == -1) {
        if (func_004C67D8() != 0) {
            row = func_004C6BA0();
            if (row == -1) {
                row = func_004C6CC0();
            }
        } else {
            row = func_004C6970();
        }
    }
    return (row == -1) ? 0 : row;
}
