/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_005C9F50(s32);
extern s32 D_00221758;
extern s32 mp_four_toggle_first_string[];
extern s32 mp_four_toggle_second_string[];
extern s32 mp_four_toggle_third_string[];

/* loads the four multiplayer-menu entries 0x3444..0x3447 into the table at D_00221758 */
void mp_four_toggle_screen_strings_load(void) {
    D_00221758 = func_L00_005C9F50(0x3444);
    mp_four_toggle_first_string[0] = func_L00_005C9F50(0x3445);
    mp_four_toggle_second_string[0] = func_L00_005C9F50(0x3446);
    mp_four_toggle_third_string[0] = func_L00_005C9F50(0x3447);
}
