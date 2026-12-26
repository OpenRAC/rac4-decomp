#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Menu {
    u8 _p0[0x118];
    s32 state;
} Menu;

typedef struct Ctx {
    u8 _p0[0x34];
    s32 *x34;
    void *buddy_list;
    u8 _p3C[0x48 - 0x3C];
    void *x48;
    void *ignore_list;
} Ctx;

typedef struct State {
    u8 _p0[0x258];
    s32 x258;
} State;

extern Ctx *mp_session;
extern Menu *mp_menu_manager;
extern s32 frontend_return_screen;
extern s32 current_level;
u8 mp_menu_wait_net_update_enabled = 0;
extern State online_session_state;

extern void mp_keyboard_polling_start(void);
extern void gfx_set_fill_color(s32, s32, s32);
extern void mp_menu_run_frame(void);
extern s32 net_set_wait_begin_callback(void *);
extern s32 net_set_wait_update_callback(void *);
extern void func_L00_00702CA0(void);
extern void net_reset_game_data(void);
extern void mp_session_state_reset(void);
extern void mp_menu_play_sound(s32);
extern void mp_settings_apply(void);
extern void mp_lobby_state_clear(void);
extern s32 mp_buddies_request(void *);
extern s32 mp_ignore_request(void *);
extern void mp_game_leave(void *);

/* Leaves the current menu screen: resets its flags, moves the menu to the state that follows the */
/* screen just left, and refreshes the connection. */
/* Handles the choice made on a menu screen: sets the state of the menu that follows, then updates and draws the parts of the screen. */
void mp_menu_return_from_screen(void)
{
    Ctx *ctx;
    Menu *menu;
    void *object;
    s32 screen;

    ctx = mp_session;
    menu = mp_menu_manager;
    object = ctx->x48;
    mp_keyboard_polling_start();
    gfx_set_fill_color(0, 0, 0);
    screen = frontend_return_screen;
    frontend_return_screen = -1;
    mp_menu_wait_net_update_enabled = 1;
    net_set_wait_begin_callback(mp_menu_run_frame);
    net_set_wait_update_callback(mp_menu_run_frame);
    switch (screen) {
    case 1:
        if (current_level != 0) {
            func_L00_00702CA0();
        }
        net_reset_game_data();
        menu->state = 0x1B;
        break;
    case 0:
        mp_session_state_reset();
        mp_menu_play_sound(0xD);
        menu->state = 0x1A;
        break;
    case 2:
        mp_session_state_reset();
        menu->state = 0xE;
        break;
    case 3:
        if (current_level != 0) {
            func_L00_00702CA0();
        }
        menu->state = 0x1B;
        break;
    case 4:
        if (current_level != 0) {
            func_L00_00702CA0();
        }
        menu->state = 0x12;
        break;
    case 5:
        if (current_level != 0) {
            func_L00_00702CA0();
        }
        mp_session_state_reset();
        menu->state = 0x18;
        break;
    case 6:
        menu->state = 0x1F;
        break;
    case 7:
        menu->state = 0x1E;
        break;
    case 8:
        menu->state = 0;
        break;
    }
    mp_settings_apply();
    if (screen == 1) {
        mp_lobby_state_clear();
    }
    if (~*ctx->x34 != 0) {
        mp_buddies_request(ctx->buddy_list);
        mp_ignore_request(ctx->ignore_list);
    }
    if (screen == 1 || (screen == 0 && online_session_state.x258 != 0)) {
        mp_game_leave(object);
    }
}
