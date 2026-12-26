#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);
extern void *local_hero_get(s32 arg0);
extern u8 D_0021EE18;
extern char pause_menu_row_format[];
extern u8 *first_player_pad;

typedef struct {
    u8 pad[0x114];
    u8 item_flag_row_text[0x1F8 - 0x114];
} PauseMenuState;
extern PauseMenuState pause_menu_states_short[];

typedef struct {
    u8 p[0xB4];
    u8 fB4[1];
} GameSettings;
extern GameSettings game_settings[];

/* Formats a player's on/off setting row from the flag selected by two bytes of the pad or
   profile record. */
void pause_menu_format_toggle_row(s32 player)
{
    PauseMenuState *menu = &pause_menu_states_short[player];
    u8 *st;
    s32 flag_index;
    s32 label;
    s32 value_text;
    char *format;
    s8 *row_text;

    if (D_0021EE18 != 0) {
        st = first_player_pad;
    } else {
        st = *(u8 **)((u8 *)local_hero_get(player) + 0x2F00);
    }
    flag_index = st[0x54C] * 4 + st[0x558];
    format = pause_menu_row_format;
    row_text = (s8 *)menu->item_flag_row_text;
    label = text_get(0x3209);
    value_text = text_get(game_settings[0].fB4[flag_index] ? 0x175 : 0x176);
    libc_sprintf(row_text, format, label, value_text);
}
