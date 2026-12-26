#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    f32 lo;
    f32 hi;
} Range;

extern f32 rand_range_pal(f32, f32);
extern Range vehicle_wreck_pulse_rate_range;
extern Range D_00221610;

void vehicle_wreck_tick_pulses(u8 *arg0) {
    f32 *p;
    s32 i;

    p = (f32 *)(*(u8 **)(arg0 + 0xAC) + 0x80);
    i = 3;
    do {
        i--;
        p[-4] += p[0];
        if (p[-4] >= 1.0f) {
            p[-4] = 0.0f;
            p[0] = rand_range_pal(vehicle_wreck_pulse_rate_range.lo, vehicle_wreck_pulse_rate_range.hi) * 0.020000001f;
            p[-8] = rand_range_pal(D_00221610.lo, D_00221610.hi);
        }
        p++;
    } while (i >= 0);
}
