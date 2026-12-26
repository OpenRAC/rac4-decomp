#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef s32 (*Callback)(s32);

typedef struct {
    u8 unknown0[0x10];
    s32 value;
    u8 tail[0x1E4];
} State;
extern State pause_menu_states[];
extern void ui_list_set_selection(s32, s32);
extern void pause_menu_clear_items(s32);
extern char *text_get(s32);
extern void pause_menu_add_item(s32, const char *, Callback, s32);
extern void pause_menu_show_list(s32, Callback, const char *);
extern s32 pause_menu_open_help_log(s32);
extern s32 pause_menu_open_picture_list(s32);
extern s32 pause_menu_fifth_page_back(s32);

/* Fills and opens the fifth pause menu page with two entries and a return entry. */
void pause_menu_build_fifth_page(s32 index)
{
    ui_list_set_selection(index, pause_menu_states[index].value);
    pause_menu_clear_items(index);
    pause_menu_add_item(index, text_get(0x1CF), pause_menu_open_help_log, 1);
    pause_menu_add_item(index, text_get(0x2387), pause_menu_open_picture_list, 1);
    pause_menu_add_item(index, text_get(0x362D), pause_menu_fifth_page_back, 1);
    pause_menu_show_list(index, pause_menu_fifth_page_back, text_get(0x106));
}
