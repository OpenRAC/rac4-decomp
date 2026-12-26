#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct MeterOverlay {
    s32 f0;
    s32 mode;
    u8 pad8[0x18];
    f32 fade;
    u8 f24;
    u8 f25;
    u8 pad26[6];
    u8 f2C;
} MeterOverlay;

extern MeterOverlay meter_overlay_state;
extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void meter_overlay_animate_value(void);
extern void meter_overlay_pulse_low_value(void);
extern void func_004B5380(void);
extern void gui_id_base_clear(s32 *a0);

/* Per-frame update of the meter overlay: fades in, stays active updating the value, or fades out
   and removes itself, according to its mode. */
void meter_overlay_update(s32 *descriptor)
{
    switch (meter_overlay_state.mode) {
    case 2:
        if (math_approach_fraction(&meter_overlay_state.fade, 1.0f, 0.0f, 0.05f) == 0.0f)
            meter_overlay_state.mode = 0;
        else
            func_004B5380();
        break;
    case 1:
        meter_overlay_state.mode = 0;
        meter_overlay_state.fade = 1.0f;
        break;
    case 4:
        if (math_approach_fraction(&meter_overlay_state.fade, 0.0f, 0.0f, 0.05f) != 0.0f)
            func_004B5380();
        else
            meter_overlay_state.mode = 3;
        break;
    case 3:
        meter_overlay_state.fade = 0.0f;
        gui_id_base_clear(descriptor);
        break;
    case 0:
        meter_overlay_state.f25 = 0;
        if (meter_overlay_state.f2C)
            meter_overlay_animate_value();
        meter_overlay_pulse_low_value();
        break;
    }
}
