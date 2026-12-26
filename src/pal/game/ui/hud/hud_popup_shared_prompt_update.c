/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 func_00497768(s32 *pending, s32 *level, s32 max_level);
extern void ui_plate_set_rect_from_element(s32 param_a, s32 param_b, s32 source);
extern f32 math_unlerp_clamped(f32 value, f32 lower, f32 upper);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern void ui_plate_show(s32 mode, s32 index);
extern void ui_plate_hide(s32 player, s32 index);

extern s32 hud_popup_shared_short[];

// Step the `hud_popup_shared_short`[7]/[8] counter pair (level up to 25) with func_00497768;
// when the level leaves zero call `ui_plate_set_rect_from_element`(4, 0, 0xE0002). Pass level/25,
// remapped from [0.8, 1.0] by `math_unlerp_clamped`, to `gui_element_set_alpha` for 0xE0002, set
// or clear the marker of entry 0 of table 4 depending on level/25 > 0, and clear
// bit 1 of `hud_popup_shared_short`[9] when the level dropped to zero.
void hud_popup_shared_prompt_update(void) {
    s32 result;
    f32 amount;

    result = func_00497768(&hud_popup_shared_short[7], &hud_popup_shared_short[8], 25);
    if (result == 1) {
        ui_plate_set_rect_from_element(4, 0, 0xE0002);
    }
    amount = (f32)hud_popup_shared_short[8] / 25.0f;
    gui_element_set_alpha(0xE0002, math_unlerp_clamped(amount, 0.8f, 1.0f));
    if (amount > 0.0f) {
        ui_plate_show(4, 0);
    } else {
        ui_plate_hide(4, 0);
    }
    if (result == 2) {
        hud_popup_shared_short[9] &= ~2;
    }
}
