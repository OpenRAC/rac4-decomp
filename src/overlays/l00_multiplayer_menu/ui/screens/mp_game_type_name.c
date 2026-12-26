#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern const char *D_004EE640[];
extern const char str_err_bad_game_type[];
extern void mp_game_type_names_load(void);

/* Returns one of five strings by index (0, 3, 4, 1, 2 select table slots 0 to 4), filling the
   table on first use; other indices give a default string. */
const char *mp_game_type_name(s32 index)
{
    const char *result;

    if (D_004EE640[0] == NULL)
        mp_game_type_names_load();

    switch (index) {
    case 0:
        result = D_004EE640[0];
        break;
    case 3:
        result = D_004EE640[1];
        break;
    case 4:
        result = D_004EE640[2];
        break;
    case 1:
        result = D_004EE640[3];
        break;
    case 2:
        result = D_004EE640[4];
        break;
    default:
        result = str_err_bad_game_type;
        break;
    }
    return result;
}
