#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern s32 ui_full_screen_message_box[];
extern s32 ui_player_message_boxes[];
extern s32 *hero_count_ptr;
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 gui_context_current_pal(void);
extern s32 *local_hero_get_pal(s32);
extern f32 ui_value_approach_quick(void *, s32);
extern void ui_message_box_handle_input(s32);
extern void ui_message_box_apply_fade_pal(s32);
extern void ui_player_set_lock_owner_pal(s32, s32, s32);

/* Updates the current context's message box: eases its fade, handles input while open and keeps
   the players' menus locked while it is visible. */
void ui_message_box_update(void) {
    s32 context = gui_context_current_pal();
    s32 *box;
    s32 *hero;

    if (context == 4) {
        box = ui_full_screen_message_box;
    } else {
        box = ui_player_message_boxes + context * 0x80;
    }
    hero = local_hero_get_pal(context);
    if (ui_value_approach_quick(box + 1, ((u8 *)box)[0]) == 0.0f) {
        if (((u8 *)box)[0] != 0 && ((u8 *)box)[0x1C] == 0) {
            ui_message_box_handle_input(context);
        }
    } else {
        ui_message_box_apply_fade_pal(context);
    }
    if (*(f32 *)(box + 1) == 0.0f) {
        return;
    }
    if (context == 4) {
        for (context = 0; context < *hero_count_ptr; context++) {
            ui_player_set_lock_owner_pal(context, 3, 4);
        }
        return;
    }
    *(s16 *)((u8 *)hero + 0x3BA) = 3;
    ui_player_set_lock_owner_pal(context, 3, 4);
    if (is_online_game == 0 && D_0021EE58 == 1) {
        ui_player_set_lock_owner_pal((u32)context < 1, 3, 4);
    }
}
