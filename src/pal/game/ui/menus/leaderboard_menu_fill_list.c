#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct { s32 f0; char *f4; s32 f8; } Entry;
typedef struct { s32 f0; s32 f4; s32 f8; } Row;
typedef struct { u8 pad0[0x528 - 0x4BC]; } List;
typedef struct { s32 f0; s32 f4; u8 pad8[0x4BC - 8]; List list; } Slot;

extern s32 text_format_signed_number(char *, s32, s32);
extern void ui_list_clear_rows(void *);
extern void ui_list_set_selected(void *, s32);
extern void ui_list_insert_row_pal(void *, s32, s32);
extern void leaderboard_fill_entries(void);
extern void leaderboard_update_entry_scores(void);
extern s32 leaderboard_sort(void);
extern s32 gui_context_current_pal(void);
extern Slot leaderboard_menus[];
extern Entry leaderboard_menu_rows[];
extern Entry leaderboard_menu_selected_row;
extern Row leaderboard_entries[];
extern char leaderboard_menu_value_texts[][15];
u8 D_0021FCB8 = 0;
s32 D_0021FCBC = 0;
char leaderboard_player_value_text[8] = {0};

void leaderboard_menu_fill_list(void)
{
    Slot *slot;
    s32 i;
    s32 ofs;

    slot = &leaderboard_menus[gui_context_current_pal()];
    leaderboard_fill_entries();
    leaderboard_update_entry_scores();
    D_0021FCBC = leaderboard_sort();
    ui_list_clear_rows(&slot->list);
    for (i = 0; i < 11; i++) {
        ui_list_insert_row_pal(&slot->list, (s32)&leaderboard_menu_rows[i], -1);
        leaderboard_menu_rows[i].f0 = leaderboard_entries[i].f0;
        leaderboard_menu_rows[i].f8 = leaderboard_entries[i].f8;
        text_format_signed_number(leaderboard_menu_value_texts[i], leaderboard_entries[i].f4, 0);
        leaderboard_menu_rows[i].f4 = leaderboard_menu_value_texts[i];
    }
    ofs = D_0021FCBC * 12;
    if (D_0021FCBC < 11) {
        D_0021FCB8 = 1;
        ui_list_set_selected(&slot->list, D_0021FCBC);
    }
    ui_list_insert_row_pal(&slot->list, (s32)&leaderboard_menu_selected_row, -1);
    text_format_signed_number(leaderboard_player_value_text, leaderboard_entries[D_0021FCBC].f4, 0);
    leaderboard_menu_selected_row.f4 = leaderboard_player_value_text;
    slot->f4 &= ~1;
    leaderboard_menu_selected_row.f0 = leaderboard_entries[D_0021FCBC].f0;
    leaderboard_menu_selected_row.f8 = leaderboard_entries[D_0021FCBC].f8;
}
