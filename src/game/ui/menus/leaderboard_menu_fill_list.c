#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u32 kind;
    s32 value;
    s32 icon;
} Item;

typedef struct {
    s32 pad0;
    s32 flags;
    u8 pad8[0x4B4];
    u8 list[0x6C];
} View;

extern s32 gui_context_current(void);
extern void leaderboard_fill_entries(void);
extern void leaderboard_update_entry_scores(void);
extern s32 leaderboard_sort(void);
extern void ui_list_clear_rows(void *);
extern void ui_list_set_selected(void *, s32);
extern void ui_list_insert_row(void *, Item *, s32);
extern void text_format_signed_number(char *, s32, s32);

extern View leaderboard_menus[];
extern Item leaderboard_menu_rows[];
extern Item leaderboard_menu_selected_row;
extern Item leaderboard_entries[];
extern char leaderboard_menu_value_texts[][15];

s32 D_0021FC14 = 0;
u8 leaderboard_highlight_visible = 0;
char leaderboard_player_value_text[8] = {0};

/* Selects a numbered row, if n is one. */
static __inline__ void choose(void *l, s32 n) { if (n < 11) { leaderboard_highlight_visible = 1; ui_list_set_selected(l, n); } }

/* Appends a row to the menu. */
static __inline__ void add(void *l, Item *i) { ui_list_insert_row(l, i, -1); }

/* Fills the player's menu with its eleven numbered rows and a last row for the current choice. */
void leaderboard_menu_fill_list(void) {
    View *view = &leaderboard_menus[gui_context_current()];
    void *list;
    Item *row;
    s32 i;

    leaderboard_fill_entries();
    leaderboard_update_entry_scores();
    list = view->list;
    D_0021FC14 = leaderboard_sort();
    ui_list_clear_rows(list);
    for (i = 0; i < 11; i++) {
        ui_list_insert_row(view->list, &leaderboard_menu_rows[i], -1);
        leaderboard_menu_rows[i].kind = leaderboard_entries[i].kind;
        leaderboard_menu_rows[i].icon = leaderboard_entries[i].icon;
        text_format_signed_number(leaderboard_menu_value_texts[i], leaderboard_entries[i].value, 0);
        leaderboard_menu_rows[i].value = (s32)leaderboard_menu_value_texts[i];
    }
    /* FAKEMATCH: this first value of row is not used. The disc loads the size of a row (li $s2, 12) before the test in choose() and
     * keeps it for the reads of `leaderboard_entries` behind the last call: cse joins equal constants across a skipped block, so an index into a table
     * of such rows has to stand in front of the test; the index itself is dead and goes away. */
    row = &leaderboard_menu_rows[D_0021FC14];
    choose(view->list, D_0021FC14);
    row = &leaderboard_menu_selected_row;
    add(view->list, row);
    text_format_signed_number(leaderboard_player_value_text, leaderboard_entries[D_0021FC14].value, 0);
    row->value = (s32)leaderboard_player_value_text;
    view->flags &= ~1;
    row->kind = leaderboard_entries[D_0021FC14].kind;
    row->icon = leaderboard_entries[D_0021FC14].icon;
}
