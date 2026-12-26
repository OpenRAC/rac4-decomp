#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
f32 dpad_hud_popup_timer = 0.0f;
s32 dpad_hud_update_mask = 0;
extern s32 dpad_hud_widgets;
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_alpha(s32, f32), gui_element_set_position(s32, f32, f32);
extern f32 lerp_float(f32, f32, f32);
/* Fades element 100 of the d-pad panel out by 0.05 per frame, raising or lowering it slightly on
   the way, and clears update bit 8 when done. */
void dpad_hud_fade_popup(void)
{
    dpad_hud_popup_timer -= 0.05f;
    gui_element_set_alpha(ui_id_offset(&dpad_hud_widgets, 100), dpad_hud_popup_timer);
    if (dpad_hud_popup_timer <= 0.0f)
        dpad_hud_update_mask &= ~8;
    else if (dpad_hud_popup_timer < 1.0f) {
        s32 id = ui_id_offset(&dpad_hud_widgets, 100);
        f32 y = lerp_float(0.74f, 0.7f, dpad_hud_popup_timer);
        gui_element_set_position(id, 0.128f, y);
    }
}
