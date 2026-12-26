/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 hud_popup_shared_short[];
extern s32 hud_popup_shared_prompt_timer[];
extern f32 math_unlerp_clamped(f32, f32, f32);
extern s32 ui_prompt_step_fade(s32 *pending, s32 *level, s32 max_level);
extern void ui_plate_set_rect_from_element(s32 param_a, s32 param_b, s32 source);
extern void ui_plate_show(s32 mode, s32 index);
extern void ui_plate_hide(s32 player, s32 index);
extern s32 gui_element_set_alpha(u32 id, f32 amount);

/* Update the timer state in `hud_popup_shared_prompt_timer` and clear bit 1 of `hud_popup_shared_short`[9] when the state is 2. */
void hud_popup_shared_prompt_update(void) {
    f32 temp_f20;
    s32 temp_v0;

    temp_v0 = ui_prompt_step_fade(hud_popup_shared_prompt_timer, hud_popup_shared_prompt_timer + 1, 0x19);
    if (temp_v0 == 1) {
        ui_plate_set_rect_from_element(4, 0, 0xE0002);
    }
    temp_f20 = (f32) hud_popup_shared_prompt_timer[1] / 25.0f;
    gui_element_set_alpha(0xE0002, math_unlerp_clamped(temp_f20, 0.8f, 1.0f));
    if (temp_f20 > 0.0f) {
        ui_plate_show(4, 0);
    } else {
        ui_plate_hide(4, 0);
    }
    if (temp_v0 == 2) {
        hud_popup_shared_short[9] &= ~2;
    }
}
