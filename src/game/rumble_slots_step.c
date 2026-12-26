#include "common.h"
#include "pal/record_003D6498.h"
#include "names/game.h"
#include "names/game_data.h"
extern PalRecord003D6498 rumble_slots[][8];

extern f32 math_cos(f32);

// Steps the 8 `rumble_slots` records of the slot state selects (delay f4, life f6, phase f8, shape f0 over period fA + fC), averages the levels into out[f2] or a scale sum (f3), scales out by sum / 255; returns the active count.
s32 rumble_slots_step(s32 *out, u8 *state)
{
    s32 index = 0;
    s32 count = 0;
    s32 sum[2];
    s32 weight[2];
    s32 total[2];
    s32 i;
    PalRecord003D6498 *e;

    if (state) {
        if (state[0x558] == 0xFF)
            return 0;
        index = state[0x54C] * 4 + state[0x558];
    }

    for (i = 0; i < 2; i++) {
        out[i] = 0;
        sum[i] = 0;
        weight[i] = 0;
        total[i] = 0;
    }

    for (i = 0; i < 8; i++) {
        s32 value;
        s32 phase;

        e = &rumble_slots[index][i];
        if (e->f0 == 0)
            continue;
        count++;
        if (e->f1 == 0) {
            if ((s16)e->f6-- <= 0)
                e->f0 = 0;
        }
        if ((s16)e->f4 != 0) {
            e->f4--;
            continue;
        }
        value = 0;
        e->f8++;
        phase = (s16)e->f8 % ((s16)e->fA + (s16)e->fC);
        switch (e->f0) {
        case 0:
            break;
        case 1:
            if (phase < (s16)e->fA)
                value = e->fE + e->fF;
            else
                value = e->fF;
            break;
        case 2:
            if (phase < (s16)e->fA)
                value = e->fE * phase / (s16)e->fA;
            else
                value = e->fE * ((s16)e->fC + (s16)e->fA - phase) / (s16)e->fC;
            value += e->fF;
            break;
        case 3:
            if (phase < (s16)e->fA)
                value = e->fE * phase / (s16)e->fA + e->fF;
            break;
        case 4:
            if (phase >= (s16)e->fA)
                value = e->fE * ((s16)e->fC + (s16)e->fA - phase) / (s16)e->fC + e->fF;
            break;
        case 5: {
            f32 angle;
            if (phase < (s16)e->fC)
                angle = (f32)phase * 3.1415927f / (f32)(s16)e->fC;
            else
                angle = 3.1415927f - (f32)(phase - (s16)e->fC) * 3.1415927f / (f32)(s16)e->fA;
            value = (s32)((math_cos(angle) * (f32)e->fE + (f32)e->fE) * 0.5f) + e->fF;
            if (value >= 0x100)
                value = 0xFF;
            break;
        }
        }
        if (e->f3 != 0) {
            sum[e->f2] += value;
            weight[e->f2]++;
        } else {
            out[e->f2] += value;
            total[e->f2]++;
        }
    }

    for (i = 0; i < 2; i++) {
        if (total[i] != 0)
            out[i] = out[i] / total[i];
        if (weight[i] != 0) {
            sum[i] = sum[i] / weight[i];
            out[i] = out[i] * sum[i] / 0xFF;
        }
    }
    return count;
}
