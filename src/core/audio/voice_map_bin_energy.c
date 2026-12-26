/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern f32 voice_bin_energy_range_limits[];
extern f32 voice_bin_energy_range_scales[];
extern f32 voice_bin_energy_polynomials[];

typedef union {
    f32 f;
    s32 i;
} FloatBits;

/* Maps x, clamped to a floor, through one of six fifth-degree polynomials chosen by range, after
   scaling it for that range. */
f32 voice_map_bin_energy(f32 energy) {
    FloatBits v;
    s32 range;
    f32 *coeff;
    f32 result;

    v.i = *(s32 *)&energy;
    if (v.f <= voice_bin_energy_range_limits[6]) {
        v.f = voice_bin_energy_range_limits[6];
    }
    if (voice_bin_energy_range_limits[3] < v.f) {
        if (voice_bin_energy_range_limits[2] < v.f) {
            if (voice_bin_energy_range_limits[1] < v.f) {
                range = 0;
            } else {
                range = 1;
            }
        } else {
            range = 2;
        }
    } else {
        range = 3;
        if (v.f <= voice_bin_energy_range_limits[4]) {
            range = 4;
            if (v.f <= voice_bin_energy_range_limits[5]) {
                range = 5;
            }
        }
    }
    v.f = v.f * voice_bin_energy_range_scales[range];
    coeff = voice_bin_energy_polynomials + range * 6;
    result = *coeff++;
    result *= v.f;
    result += *coeff++;
    result *= v.f;
    result += *coeff++;
    result *= v.f;
    result += *coeff++;
    result *= v.f;
    result += *coeff++;
    result *= v.f;
    result += *coeff;
    return result;
}
