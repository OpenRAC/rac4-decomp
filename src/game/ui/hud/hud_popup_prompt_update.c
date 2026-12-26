/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Updates the slot selected by `gui_context_current` from the scan result: the flag clear and the mode calls that follow it */
extern f32 math_unlerp_clamped(f32, f32, f32);
extern s32 ui_prompt_step_fade(s32 *pending, s32 *level, s32 max_level);
extern void ui_plate_set_rect_from_element(s32 param_a, s32 param_b, s32 source);
extern void ui_plate_show(s32 mode, s32 index);
extern void ui_plate_hide(s32 player, s32 index);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern s32 gui_context_current(void);
extern s32 is_online_game;
extern u8 hud_popups_short[];
extern u8 hud_popup_prompt_timers[];

/* In mode 1, advances the player's prompt meter toward 25 steps, sizing widget 0xE000C by its
   progress and clearing flag 0x10 when it finishes. */
void hud_popup_prompt_update(void)
{
    u8 *base;
    u8 *b4;
    f32 progress;
    s32 *temp_s1;
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 *temp_a0;

    temp_s2 = is_online_game;
    if (temp_s2 == 1) {
        temp_v0 = gui_context_current();
        base = hud_popup_prompt_timers;
        b4 = base + 4;
        temp_v1 = temp_v0 * 0xEC;
        temp_s1 = (s32 *)(temp_v1 + b4);
        temp_v0_2 = ui_prompt_step_fade((s32 *)(temp_v1 + base), temp_s1, 0x19);
        if (temp_v0_2 == temp_s2) {
            ui_plate_set_rect_from_element(temp_v0, 0, 0xE000C);
        }
        progress = (f32)*temp_s1 / 25.0f;
        gui_element_set_alpha(0xE000C, math_unlerp_clamped(progress, 0.8f, 1.0f));
        if (0.0f < progress) {
            ui_plate_show(temp_v0, 0);
        } else {
            ui_plate_hide(temp_v0, 0);
        }
        if (temp_v0_2 == 2) {
            temp_a0 = (s32 *)(hud_popups_short + temp_v0 * 0xEC);
            *temp_a0 &= -0x11;
        }
    }
}
