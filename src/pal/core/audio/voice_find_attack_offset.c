/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/pal/core.h"

typedef struct {
    s32 count;
    s32 cursor;
    const f32 *values;
} Ring;

typedef struct {
    f32 power[4];
    f32 cross[4];
    f32 totalPower;
    f32 totalCross;
    s32 slot;
    s32 last;
} Filter;

extern void voice_read_window(const Ring *, s32, s32, void *);
extern f32 fabsf(f32);

/* Track four rolling estimates and choose a bounded shift at the strongest change. */
s32 voice_find_attack_offset(void *state, const Ring *ring, s32 position, s32 length, f32 *work)
{
    Filter *filter = state;
    f32 *powers = filter->power;
    f32 *crosses = filter->cross;
    s32 slot = filter->slot;
    s32 limit = filter->last - 150;
    f32 power = powers[slot];
    f32 cross = crosses[slot];
    f32 totalPower = filter->totalPower;
    f32 totalCross = filter->totalCross;
    f32 scale = 1.0f;
    f32 best = 0.16f;
    s32 peak = 0;
    s32 i;
    s32 shift;
    f32 amount;

    voice_read_window(ring, position, 161, work);
    for (i = 0; i < 160; i += 2, work += 2) {
        f32 current = work[0];
        f32 next = work[1];
        f32 weighted = current * 0.031005859375f;
        f32 norm;

        slot = (slot + 1) % 4;
        power = weighted * current + power * 0.968994140625f;
        cross = weighted * next + cross * 0.968994140625f;
        weighted = fabsf(cross * totalPower - power * totalCross);
        norm = totalPower * power;
        totalPower = totalPower + power - powers[slot];
        totalCross = totalCross + cross - crosses[slot];
        powers[slot] = power;
        crosses[slot] = cross;
        if (i >= limit && weighted * scale > norm * best) {
            scale = norm;
            best = weighted;
            peak = i;
        }
    }
    filter->slot = slot;
    filter->totalPower = totalPower;
    filter->totalCross = totalCross;
    filter->last = peak;
    if (peak > 80) {
        amount = (f32)(160 - peak) * (position - (length >> 1)) * 0.0125f;
        shift = (s32)(amount + 0.5f);
        if (shift > 40)
            shift = 40;
    } else {
        amount = peak * (position - (length >> 1)) * 0.0125f;
        shift = (s32)(amount + 0.5f);
        shift = -shift;
        if (shift < -40)
            shift = -40;
    }
    return shift;
}
