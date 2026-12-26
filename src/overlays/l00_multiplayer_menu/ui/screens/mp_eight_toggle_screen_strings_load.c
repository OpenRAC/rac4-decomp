#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_005C9F50(s32);
extern s32 mp_eight_toggle_option_strings[];

// Resolve and store the eight menu resource identifiers.
void mp_eight_toggle_screen_strings_load(void) {
    mp_eight_toggle_option_strings[0] = func_L00_005C9F50(0x2626);
    mp_eight_toggle_option_strings[1] = func_L00_005C9F50(0x2627);
    mp_eight_toggle_option_strings[2] = func_L00_005C9F50(0x2622);
    mp_eight_toggle_option_strings[3] = func_L00_005C9F50(0x2628);
    mp_eight_toggle_option_strings[4] = func_L00_005C9F50(0x2624);
    mp_eight_toggle_option_strings[5] = func_L00_005C9F50(0x2623);
    mp_eight_toggle_option_strings[6] = func_L00_005C9F50(0x262A);
    mp_eight_toggle_option_strings[7] = func_L00_005C9F50(0x2625);
}
