#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 mp_game_type_names_load();
extern s32 D_004EE640[];
#define D_004EE5B8 (D_004EE640[0])

/* Returns the table of five strings, filling it on first use. */
s32 *mp_game_type_names_get(void) {
    if (mp_option_choice_strings == 0) {
        mp_game_type_names_load();
    }
    return &mp_option_choice_strings;
}
