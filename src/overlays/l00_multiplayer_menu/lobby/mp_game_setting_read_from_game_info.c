#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 value;
    s32 kind;
    s32 f08;
    s32 f0C;
} MenuOption;

typedef struct {
    u8 pad00[0x20];
    s32 f20[4];
    s32 f30;
    u8 pad34[0x140];
    s32 f174[9];
} MenuOptionValues;

extern MenuOption mp_game_setting_table_l00[];
extern s32 mp_game_settings_extract_bits(s32, s32);

/* Sends the current value of a menu option to its handler, if the option has one. */
s32 mp_game_setting_read_from_game_info(s32 index, const MenuOptionValues *values)
{
    const s32 *field = NULL;
    s32 result;
    switch (mp_game_setting_table_l00[index].kind) {
    case 2:
        field = &values->f20[0];
        break;
    case 3:
        field = &values->f20[1];
        break;
    case 4:
        field = &values->f20[2];
        break;
    case 5:
        field = &values->f20[3];
        break;
    case 6:
        field = &values->f174[0];
        break;
    case 7:
        field = &values->f174[1];
        break;
    case 8:
        field = &values->f174[2];
        break;
    case 9:
        field = &values->f174[3];
        break;
    case 11:
        field = &values->f174[4];
        break;
    case 12:
        field = &values->f174[5];
        break;
    case 13:
        field = &values->f174[6];
        break;
    case 14:
        field = &values->f174[7];
        break;
    case 15:
        field = &values->f174[8];
        break;
    case 1:
        field = &values->f30;
        break;
    }
    result = 0;
    if (field != NULL)
        result = mp_game_settings_extract_bits(index, *field);
    return result;
}
