#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad[0x154];
    s8 row_text[0xA4];
} PauseMenu;

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);
extern u16 D_00171D3C[];
extern char pause_menu_row_format[];
extern PauseMenu pause_menu_states_short[];

/* Formats the on/off row for the global setting in D_00171D3C. */
void pause_menu_format_help_messages_row(s32 player) {
    PauseMenu *menu;
    s8 *row_text;
    char *format;
    s32 label;
    s32 enabled;

    menu = &pause_menu_states_short[player];
    enabled = D_00171D3C[0] != 0;
    format = pause_menu_row_format;
    row_text = menu->row_text;
    label = text_get(0x234D);
    libc_sprintf(row_text, format, label, text_get((enabled != 0) ? 0x175 : 0x176));
}
