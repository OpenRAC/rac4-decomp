#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct MenuState {
    u8 unknown0[4];
    s32 page;
    s32 nextMode;
    s32 depth;
    u8 history[0x2C];
} MenuState;
typedef struct MenuPage {
    u32 unknown0;
    void (*leave)(s32 context);
    u32 unknown8[2];
} MenuPage;
extern MenuState ui_menu_states[];
extern MenuPage ui_menu_page_handlers[];
extern s32 is_online_game;
extern void ui_menu_switch_page(s32 context, s32 mode);
extern void ui_player_leave_menu(s32 context, s32 mode);

static inline u32 addressAdd(u32 base, u32 offset)
{
    return base + offset;
}

/* Leaves the current menu page and goes back to the previous one in the history, or calls
   `ui_player_leave_menu` with -1 when there is none. */
void ui_menu_back(s32 player)
{
    s32 context = 0;
    MenuState *state;
    void (*leave)(s32);
    if (is_online_game == 1) {
        context = player;
    }
    state = (MenuState *)((u32)ui_menu_states + (u32)context * sizeof(MenuState));
    leave = ((MenuPage *)((u32)ui_menu_page_handlers + (u32)state->page * sizeof(MenuPage)))->leave;
    if (leave) {
        leave(context);
    }
    if (state->depth > 0) {
        state->depth--;
        ui_menu_switch_page(context, *(s32 *)(addressAdd((u32)state, (u32)state->depth * 4) + 0x10));
    } else {
        ui_player_leave_menu(context, -1);
    }
}
