#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_value_approach_or_snap(f32 *value, f32 target);
extern void hud_counter_apply_fade(void);
extern void hud_multiplier_update(void);
extern void hud_counter_update_total(void);
extern void gui_id_base_clear(s32 a0);
extern s32 gui_context_current(void);
extern s32 hud_counter_states[];

/* Updates the counter HUD for a frame: fades it in or out, then animates and draws it; closes
   the screen once faded out. */
void hud_counter_update(s32 screen)
{
    s32 *counter;

    counter = (s32 *)((u8 *)hud_counter_states + gui_context_current() * 0x50);
    switch (*counter) {
    case 1:
        break;
    case 0:
        if (!(u8)ui_value_approach_or_snap((f32 *)(counter + 1), 1.0f)) {
            *counter = 1;
        }
        hud_counter_apply_fade();
        break;
    case 2:
        if (!(u8)ui_value_approach_or_snap((f32 *)(counter + 1), 0.0f)) {
            gui_id_base_clear(screen);
        }
        hud_counter_apply_fade();
        break;
    }
    hud_multiplier_update();
    hud_counter_update_total();
}
