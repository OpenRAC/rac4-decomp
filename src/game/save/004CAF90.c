#include "common.h"
#include "names/game_data.h"

s32 save_menu_mode = 0;
extern s32 func_004CAF30(s32);

// Returns 1 when the flag `save_menu_mode` is set, otherwise the result of func_004CAF30.
s32 func_004CAF90(s32 arg0) {
    s32 ret;

    if (save_menu_mode != 0) {
        ret = 1;
    } else {
        ret = func_004CAF30(arg0);
    }
    return ret;
}
