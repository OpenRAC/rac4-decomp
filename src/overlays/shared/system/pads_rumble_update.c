#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 main_pad_short[][0x5C0];
extern s32 pad_rumble_pulse_accumulators[];
extern u8 pad_rumble_enabled[];
extern f32 view_black_fade;
extern s32 is_multiplayer;

s32 func_L00_00599CA8(void *, void *);

/* Writes both actuator bytes of the eight controllers from the rumble routine's levels. The
   small motor is pulsed by accumulating its level and switching on each time the sum passes
   0xFF; it is left as it is while the pad's rumble is disabled or its view is faded out. */
void pads_rumble_update(void) {
    struct { s32 a; u8 b; u8 pad[11]; } levels;
    s32 accumulator;
    s32 i;
    u8 *controller;
    f32 val;

    for (i = 0; i < 8; i++) {
        controller = main_pad_short[i];
        if (controller[0x559] != 0) {
            func_L00_00599CA8(&levels, controller);
            if (pad_rumble_enabled[i] != 0 && (is_multiplayer == 1 || (&view_black_fade)[i] < 1.0f)) {
                accumulator = pad_rumble_pulse_accumulators[i] + levels.a;
                pad_rumble_pulse_accumulators[i] = accumulator;
                if (accumulator >= 0x100) {
                    controller[0x188] = 1;
                    pad_rumble_pulse_accumulators[i] = accumulator - 0xFF;
                } else {
                    controller[0x188] = 0;
                }
                controller[0x189] = levels.b;
            }
        } else {
            controller[0x188] = 0;
            controller[0x189] = 0;
        }
    }
}
