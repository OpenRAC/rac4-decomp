#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
f32 D_0021F738 = 0.0f;
s32 dpad_hud_update_mask = 0;
extern s32 D_002216B0;
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_alpha(s32, f32), gui_element_set_position(s32, f32, f32);
extern f32 lerp_float(f32, f32, f32);
/* Fades element 100 of the d-pad panel out by 0.05 per frame, raising or lowering it slightly on
   the way, and clears update bit 8 when done. */
void func_004AF198(void)
{
    D_0021F738 -= 0.05f;
    gui_element_set_alpha(ui_id_offset(&D_002216B0, 100), D_0021F738);
    if (D_0021F738 <= 0.0f)
        dpad_hud_update_mask &= ~8;
    else if (D_0021F738 < 1.0f) {
        s32 id = ui_id_offset(&D_002216B0, 100);
        f32 y = lerp_float(0.74f, 0.7f, D_0021F738);
        gui_element_set_position(id, 0.128f, y);
    }
}
