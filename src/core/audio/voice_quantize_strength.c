#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"
extern f32 voice_strength_levels[];

/* Finds the nearest of eight table levels to value and adds 8 when that level is nearer to
   other than previous is; returns the 4-bit code. */
s32 voice_quantize_strength(f32 previous, f32 other, f32 value) {
    f32 *var_a1;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f2;
    f32 best;
    s32 var_a0;
    s32 index;
    s32 flag;
    flag = 0;
    index = 0;
    best = value - voice_strength_levels[0];
    var_a1 = voice_strength_levels + 1;
    var_a0 = 1;
    best = best * best;
    do {
        temp_f0 = value - *var_a1;
        temp_f0_2 = temp_f0 * temp_f0;
        if (temp_f0_2 < best) {
            best = temp_f0_2;
            index = var_a0;
        }
        var_a0 += 1;
        var_a1 += 1;
    } while (var_a0 < 8);
    temp_f1 = previous - other;
    temp_f0_3 = voice_strength_levels[index] - other;
    if (temp_f0_3 * temp_f0_3 < temp_f1 * temp_f1) flag = 1;
    return index + flag * 8;
}
