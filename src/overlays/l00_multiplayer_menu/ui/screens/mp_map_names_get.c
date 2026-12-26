#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 mp_map_names_load();
extern s32 mp_option_choice_strings_view[];
#define D_004EE5B8 (D_004EE5B8_[0])

/* Returns the table at `mp_option_choice_strings`, filling it with `mp_map_names_load` on first use. */
s32 *mp_map_names_get(void) {
    if (mp_option_choice_strings == 0) {
        mp_map_names_load();
    }
    return &mp_option_choice_strings;
}
