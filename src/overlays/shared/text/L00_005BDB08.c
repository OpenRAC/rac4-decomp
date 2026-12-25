#include "common.h"
#include "names/level_00.h"

extern s8 font_color_codes_enabled_level;

/* Sets the flag that turns embedded text color codes on or off in this copy of the font code. */
void func_L00_005BDB08(s8 enabled) {
    font_color_codes_enabled_level = enabled;
}
