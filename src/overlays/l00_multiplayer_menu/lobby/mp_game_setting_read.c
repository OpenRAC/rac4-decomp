#include "common.h"
#include "pal/menu_options.h"
#include "names/level_00.h"
#include "names/levels.h"
extern MenuOption mp_game_setting_table_l00[];

/* Returns the value of a game setting from a packed settings record, choosing the word by the
   setting kind; returns 0 for a kind with no word. */
s32 mp_game_setting_read(s32 setting, const MenuOptionValues *values)
{
    const s32 *word = NULL;
    s32 result;
    switch (mp_game_setting_table_l00[setting].kind) {
    case 2:
        word = &values->f148[0];
        break;
    case 3:
        word = &values->f148[1];
        break;
    case 4:
        word = &values->f148[2];
        break;
    case 5:
        word = &values->f148[3];
        break;
    case 6:
        word = &values->f148[4];
        break;
    case 7:
        word = &values->f148[5];
        break;
    case 8:
        word = &values->f148[6];
        break;
    case 9:
        word = &values->f148[7];
        break;
    case 11:
        word = &values->f148[8];
        break;
    case 12:
        word = &values->f148[9];
        break;
    case 13:
        word = &values->f148[10];
        break;
    case 14:
        word = &values->f148[11];
        break;
    case 15:
        word = &values->f148[12];
        break;
    case 1:
        word = &values->f04;
        break;
    }
    result = 0;
    if (word != NULL)
        result = mp_game_settings_extract_bits(setting, *word);
    return result;
}
