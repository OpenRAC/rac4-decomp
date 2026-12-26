/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/lobby/mp_game_setting_pack.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "pal/menu_options.h"
#include "names/level_00.h"
#include "names/levels.h"
extern MenuOption mp_game_setting_table_l00[];

extern s32 mp_game_setting_value_get(s32 *values, s32 index);
extern void mp_game_settings_insert_bits(s32 index, u32 *word, s32 value);

/* Copy one indexed value into the selected packed setting. */
static inline void copy_setting(s32 *values, s32 index, u8 *settings, s32 base, s32 reverse_first_pair)
{
    u32 *word = 0;

    switch (mp_game_setting_table_l00[index].kind) {
    case 1:
    case 10:
        break;
    case 2:
        word = (u32 *)(settings + base + (reverse_first_pair ? 4 : 0));
        break;
    case 3:
        word = (u32 *)(settings + base + (reverse_first_pair ? 0 : 4));
        break;
    case 4:
        word = (u32 *)(settings + base + 0x8);
        break;
    case 5:
        word = (u32 *)(settings + base + 0xC);
        break;
    case 6:
        word = (u32 *)(settings + base + 0x10);
        break;
    case 7:
        word = (u32 *)(settings + base + 0x14);
        break;
    case 8:
        word = (u32 *)(settings + base + 0x18);
        break;
    case 9:
        word = (u32 *)(settings + base + 0x1C);
        break;
    case 11:
        word = (u32 *)(settings + base + 0x20);
        break;
    case 12:
        word = (u32 *)(settings + base + 0x24);
        break;
    case 13:
        word = (u32 *)(settings + base + 0x28);
        break;
    case 14:
        word = (u32 *)(settings + base + 0x2C);
        break;
    case 15:
        word = (u32 *)(settings + base + 0x30);
        break;
    default:
        break;
    }
    if (word != 0) {
        mp_game_settings_insert_bits(index, word, mp_game_setting_value_get(values, index));
    }
}


/* Writes the value for one setting from the unpacked array into its packed word at offset 0x148
   of the settings block. */
void mp_game_setting_write(s32 *values, s32 setting, u8 *settings)
{
    copy_setting(values, setting, settings, 0x148, 0);
}
