#include "common.h"
#include "vu0.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef struct {
    f32 amplitude;
    f32 angle;
    f32 length;
    f32 phase;
    f32 x;
    f32 y;
    f32 speed;
} Wave;

extern Wave water_surface_waves[];
extern f32 D_00223570;
extern f32 *water_surface_vu_data;
extern f32 angle_wrap_pi(f32);

/* Stores the two lanes of the resident VU0 program for an angle: the cosine and the sine, in this order. */
static __inline__ void cos_sin(f32 *result, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    result[0] = vec_x(lanes);
    result[1] = vec_x(__builtin_prot3w(lanes));
}

/* Fills the eight-wide table with the height, slope and direction terms of the eight waves for three points and a time. */
void water_surface_compute_wave_terms(f32 *point, f32 *across, f32 *along, f32 time) {
    s32 i;

    for (i = 0; i < 8; i++) {
        f32 pair[2];
        f32 heightCos, heightSin, acrossCos, acrossSin, alongCos, alongSin, stepCos, stepSin;
        f32 amplitude = water_surface_waves[i].amplitude;
        f32 x = water_surface_waves[i].x;
        f32 y = water_surface_waves[i].y;
        f32 phase = water_surface_waves[i].phase;
        f32 speed = water_surface_waves[i].speed;

        cos_sin(pair, angle_wrap_pi(x * point[0] + y * point[1] + speed * time + phase));
        heightSin = pair[1] * amplitude;
        heightCos = pair[0] * amplitude;
        cos_sin(pair, angle_wrap_pi(x * across[0] + y * across[1]));
        acrossSin = pair[1];
        acrossCos = pair[0];
        cos_sin(pair, angle_wrap_pi(x * along[0] + y * along[1]));
        alongSin = pair[1];
        alongCos = pair[0];
        cos_sin(pair, angle_wrap_pi(D_00223570 * (x * across[0] + y * across[1])));
        stepSin = pair[1];
        stepCos = pair[0];
        water_surface_vu_data[i] = heightSin;
        water_surface_vu_data[i + 8] = heightCos;
        water_surface_vu_data[i + 16] = acrossSin;
        water_surface_vu_data[i + 24] = acrossCos;
        water_surface_vu_data[i + 32] = alongSin;
        water_surface_vu_data[i + 40] = alongCos;
        water_surface_vu_data[i + 48] = -x;
        water_surface_vu_data[i + 56] = -y;
        water_surface_vu_data[i + 116] = stepSin;
        water_surface_vu_data[i + 124] = stepCos;
    }
}
