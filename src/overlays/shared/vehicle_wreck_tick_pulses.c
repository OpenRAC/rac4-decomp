/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern f32 func_L00_005E6118(f32, f32);

typedef struct {
    f32 f0;
} Type2;

extern Type2 vehicle_wreck_pulse_rate_range;
extern Type2 D_00221560;
extern f32 D_0022155C[];
extern f32 D_00221564[];

typedef struct {
    u8 pad0[0x60];
    f32 pulse_value[4];
    f32 phase[4];
    f32 phase_rate[4];
} PulsingSlots;

// Ticks four timers: adds each delta, and on expiry restarts it with two scaled values.
void vehicle_wreck_tick_pulses(u8 *arg0) {
    PulsingSlots *s = *(PulsingSlots **)(arg0 + 0xAC);
    s32 i;

    for (i = 0; i < 4; i++) {
        s->phase[i] += s->phase_rate[i];
        if (s->phase[i] >= 1.0f) {
            s->phase[i] = 0.0f;
            s->phase_rate[i] = func_L00_005E6118(vehicle_wreck_pulse_rate_range.f0, D_0022155C[0]) * 0.016666668f;
            s->pulse_value[i] = func_L00_005E6118(D_00221560.f0, D_00221564[0]);
        }
    }
}
