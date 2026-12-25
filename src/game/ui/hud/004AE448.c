#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern s32 game_state;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 D_002216B0;
extern u8 dpad_hud_states[];
s32 D_0021F718[2] = { 0x4000, 0x8000 };
s32 dpad_hud_update_mask = 0;
extern s32 func_00497458(s32 playerIndex, u32 previousState);
extern s32 ui_value_approach_or_snap(f32 *value, f32 target);
extern s32 func_004A7C08(s32 arg0);
extern u8 func_004A7C30(s32 arg0);
extern void func_004AE708(void);
extern void dpad_hud_apply_fade(void);
extern s32 func_004AE820(s32);
extern s32 dpad_direction_just_pressed(s32 arg0);
extern void func_004AE910(void);
extern void dpad_hud_update_icons(void);
extern void dpad_hud_update_colors(void);
extern void func_004AF198(void);
extern void func_004AF280(void);
extern void func_004AF338(s32);
extern void func_005014B0(s32 *a0);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern s32 gui_context_current(void);

/* Per-frame update of the d-pad panel: fades it in or out, handles newly pressed d-pad
   directions while active, and runs the redraw steps selected by the update mask. */
void func_004AE448(s32 *descriptor)
{
    s32 player = gui_context_current();
    f32 *state = (f32 *)(dpad_hud_states + player * 0x64);
    s32 i;

    switch (*(s32 *)state) {
    case 0:
        if (!(u8)ui_value_approach_or_snap(&state[1], 1.0f))
            *(s32 *)state = 1;
        dpad_hud_apply_fade();
        break;
    case 2:
        if (!(u8)ui_value_approach_or_snap(&state[1], 0.0f))
            func_005014B0(descriptor);
        dpad_hud_apply_fade();
        break;
    case 1:
        if (game_state == 0 || game_state == 4) {
            if (func_00497458(player, 5)) {
                if (is_online_game != 0 || D_0021EDD8 != 1 || !func_004A7C08(player)) {
                    for (i = 0; i < 4; i++) {
                        if (!func_004AE820(i) && dpad_direction_just_pressed(D_0021F718[i]))
                            func_004AF338(i);
                    }
                }
            }
        }
        if (is_online_game == 0 && D_0021EDD8 == 1) {
            if (func_004A7C30(player))
                ui_value_approach_or_snap(&state[24], 0.0f);
            else
                ui_value_approach_or_snap(&state[24], 1.0f);
            gui_element_set_alpha(D_002216B0, state[24]);
        }
        break;
    }
    dpad_hud_update_mask |= 0x15;
    if (is_online_game == 0 && D_0021EDD8 == 1)
        func_004AE708();
    if (dpad_hud_update_mask & 1)
        func_004AE910();
    if (dpad_hud_update_mask & 2)
        dpad_hud_update_icons();
    if (dpad_hud_update_mask & 4)
        dpad_hud_update_colors();
    if (dpad_hud_update_mask & 8)
        func_004AF198();
    if (dpad_hud_update_mask & 0x10)
        func_004AF280();
}
