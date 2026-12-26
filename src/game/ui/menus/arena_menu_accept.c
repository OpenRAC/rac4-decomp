#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct State {
    u8 prefix[8];
    s32 delay;
    u8 active;
    u8 rest[0x527];
} State;

extern State arena_menus[];
extern u8 D_0021F93A;
extern u8 D_0021F938;
extern u8 D_0021F939;
extern s32 gui_context_current(void);
extern void pause_menu_request_open_sound(void);
extern void ui_windows_set_count(s32 context, s32 count);
extern void ui_boxes_set_count(s32 context, s32 count);
extern void ui_menu_switch_page(s32 context, s32 mode);

/* Clears the three pending flags, removes the current player's selector and buttons, sets a
   30-unit delay and the closing state. */
void arena_menu_accept(void)
{
    s32 player = gui_context_current();
    State *menu = (State *)((u32)arena_menus + (u32)player * sizeof(State));
    pause_menu_request_open_sound();
    D_0021F93A = 0;
    D_0021F938 = 0;
    D_0021F939 = 0;
    ui_windows_set_count(player, 0);
    ui_boxes_set_count(player, 0);
    menu->delay = 30;
    menu->active = 1;
    ui_menu_switch_page(player, 0);
}
