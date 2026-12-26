/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern const char *text_get(s32 id);
extern const char *D_L00_00221818;
extern const char *mp_four_toggle_first_string[];
extern const char *mp_four_toggle_second_string[];
extern const char *mp_four_toggle_third_string[];

/* Cache the four consecutive menu labels. */
void mp_four_toggle_screen_strings_load(void)
{
    D_L00_00221818 = text_get(0x3444);
    mp_four_toggle_first_string[0] = text_get(0x3445);
    mp_four_toggle_second_string[0] = text_get(0x3446);
    mp_four_toggle_third_string[0] = text_get(0x3447);
}
