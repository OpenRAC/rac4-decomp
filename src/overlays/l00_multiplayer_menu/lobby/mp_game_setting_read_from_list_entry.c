#include "common.h"
#include "pal/menu_options.h"
#include "names/level_00.h"
#include "names/levels.h"

extern MenuOption mp_game_setting_table_l00[];
extern s32 mp_game_settings_extract_bits(s32 index, s32 value);

/* Picks the field that the option's kind selects and applies the option to its value. */
s32 mp_game_setting_read_from_list_entry(s32 index, const MenuOptionMixedValues *values)
{
    const s32 *word = NULL;
    const u16 *half = NULL;
    s32 result;

    switch (mp_game_setting_table_l00[index].kind) {
    case 2:
        half = &values->f20[1];
        break;
    case 3:
        half = &values->f20[2];
        break;
    case 4:
        word = &values->f28[0];
        break;
    case 5:
        word = &values->f28[1];
        break;
    case 6:
        word = &values->f28[2];
        break;
    case 7:
        word = &values->f28[3];
        break;
    case 8:
        word = &values->f28[4];
        break;
    case 9:
        word = &values->f28[5];
        break;
    case 11:
        word = &values->f28[6];
        break;
    case 12:
        word = &values->f28[7];
        break;
    case 13:
        word = &values->f28[8];
        break;
    case 14:
        word = &values->f28[9];
        break;
    case 15:
        word = &values->f28[10];
        break;
    case 1:
        half = &values->f20[0];
        break;
    }
    result = 0;
    if (word != NULL)
        result = mp_game_settings_extract_bits(index, *word);
    else if (half != NULL)
        result = mp_game_settings_extract_bits(index, *half);
    return result;
}
