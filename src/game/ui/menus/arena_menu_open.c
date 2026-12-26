#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_play_sound(s32 arg0);
extern s32 arena_menu_get_screen(s32 index);
extern void gui_id_base_reset(s32 arg0);
extern void gui_context_select(s32 a);
extern s32 gui_context_current(void);
extern void gui_queue_screen(s32 arg0);
extern s32 current_challenge_index;
extern u8 D_0021F939;
extern u8 D_0021F93A;

u8 D_0021F8E8 = 0;

/* Under the given player's context, registers and activates the challenge list screen; plays
   menu sound 5 unless suppressed, and may set D_0021F93A. */
void arena_menu_open(s32 player) {
    s32 saved_player;
    s32 flag;

    saved_player = gui_context_current();
    gui_context_select(player);
    gui_id_base_reset(arena_menu_get_screen(player));
    gui_queue_screen(arena_menu_get_screen(player));
    gui_context_select(saved_player);
    flag = D_0021F8E8;
    if (flag == 0) {
        ui_play_sound(5);
    } else {
        D_0021F8E8 = 0;
    }
    flag = current_challenge_index;
    if (flag == -1) {
        if (D_0021F939 == 0) {
            D_0021F93A = 1;
        }
    }
}
