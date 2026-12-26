/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

void mp_eight_toggle_screen_strings_load(void);
extern s32 str_err_bad_weapon[];
extern void *mp_eight_toggle_option_strings[];
/* Returns string number index (0 to 7) of the eight-option screen's table, filling the table on
   first use; larger indices give a default string. */
void *mp_eight_toggle_screen_string(s32 arg0) {
    void *r;
    if (mp_eight_toggle_option_strings[0] == NULL) {
        mp_eight_toggle_screen_strings_load();
    }
    if (arg0 < 8) {
        r = mp_eight_toggle_option_strings[arg0];
    } else {
        r = str_err_bad_weapon;
    }
    return r;
}
