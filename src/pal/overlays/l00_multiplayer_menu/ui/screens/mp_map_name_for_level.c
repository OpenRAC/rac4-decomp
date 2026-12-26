#include "common.h"
#include "pal/menu_labels.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern const char *mp_option_choice_strings_l00[];
extern const char str_err_bad_map[];
extern void mp_map_names_load(void);

/* Load the cached menu label or the fallback text. */
const char *mp_map_name_for_level(s32 identifier)
{
    const char *label;

    if (mp_option_choice_strings_l00[0] == 0) {
        mp_map_names_load();
    }

    switch (identifier) {
#define LOAD_LABEL(identifier, index) case identifier: label = D_L00_004EEAC8[index]; break;
        PAL_MENU_LABELS(LOAD_LABEL)
#undef LOAD_LABEL
    default:
        label = str_err_bad_map;
        break;
    }
    return label;
}
