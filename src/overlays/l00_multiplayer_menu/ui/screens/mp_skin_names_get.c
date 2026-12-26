#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

void mp_skin_names_load();
extern s32 mp_two_list_option_strings[];
#define D_004EE5B8 (D_004EE5E8[0])

/* Returns the string table of the two-list screen's second list, filling it on first use. */
s32 *mp_skin_names_get(void) {
    if (mp_option_choice_strings == 0) {
        mp_skin_names_load();
    }
    return &mp_option_choice_strings;
}
