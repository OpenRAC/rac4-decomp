#include "common.h"

#include "pal/menu_state_00309940.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
extern f32 math_approach_fraction_pal(f32 *, f32 target, f32 fraction, f32 minimum);
extern void func_004B6270(void);
extern void gui_id_base_clear(void *descriptor);
extern void meter_overlay_animate_value(void);
extern void meter_overlay_pulse_low_value(void);

/* Per-frame update of the meter overlay: fades in, stays active updating the value, or fades out
   and removes itself, according to its mode. */
void meter_overlay_update(void *descriptor)
{
    f32 *progress;

    switch (meter_overlay_state[0].phase) {
    case 2:
        progress = &meter_overlay_state[0].progress;
        if (math_approach_fraction_pal(progress, 1.0f, 0.0f, 0.05f) != 0.0f) {
            goto pending;
        }
        *(s32 *)((u32)progress - 0x1C) = 0;
        break;
    case 1:
        meter_overlay_state[0].phase = 0;
        meter_overlay_state[0].progress = 1.0f;
        break;
    case 4:
        progress = &meter_overlay_state[0].progress;
        if (math_approach_fraction_pal(progress, 0.0f, 0.0f, 0.05f) != 0.0f) {
        pending:
            func_004B6270();
        } else {
            *(s32 *)((u32)progress - 0x1C) = 3;
        }
        break;
    case 3:
        meter_overlay_state[0].progress = 0.0f;
        gui_id_base_clear(descriptor);
        break;
    case 0:
        meter_overlay_state[0].flag25 = 0;
        if (meter_overlay_state[0].update) {
            meter_overlay_animate_value();
        }
        meter_overlay_pulse_low_value();
        break;
    }
}
