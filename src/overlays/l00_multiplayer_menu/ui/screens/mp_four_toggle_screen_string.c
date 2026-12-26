#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

void mp_four_toggle_screen_strings_load();
extern s32 str_err_bad_weapon[];
s32 D_00221758 = 0;

/* returns entry arg0 of the table at D_00221758 when arg0 is below 8, else the address of `str_err_bad_weapon` */
s32 mp_four_toggle_screen_string(s32 arg0) {
    s32 result;

    if (D_00221758 == 0) {
        mp_four_toggle_screen_strings_load();
    }
    if (arg0 < 8) {
        result = *(s32 *)((arg0 * 4) + (u32)&D_00221758);
    } else {
        result = (s32)str_err_bad_weapon;
    }
    return result;
}
