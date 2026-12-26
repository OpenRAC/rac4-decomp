/* cflags: @divpad */
/* Ported from func_L02_00310368 in OpenRAC rac3-decomp (src/levels/shared/L02_0030FA80.c at 88d1ecc5f9, GPL-3): the rac3-decomp contributors' C, renamed to rac4's symbols. */
#include "common.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef struct { f32 far_value; f32 slope; } FogRamp;
extern f32 water_surface_fog_near;
extern FogRamp water_surface_fog_far;
extern f32 water_surface_fog_offset;
extern f32 D_0023CA60[];

/* Computes the fog ramp of a water surface from its two fog percentages and two distances. */
void water_surface_calc_fog_ramp(void *surface) {
    u8 *p = surface;
    f32 near_value = (100.0f - (f32)p[0x3D]) * 2.55f;
    f32 far_value = (100.0f - (f32)p[0x3E]) * 2.55f;
    f32 near_distance = *(f32 *)(p + 0x40) * 1024.0f;
    f32 far_distance = *(f32 *)(p + 0x44) * 1024.0f;
    f32 inv;

    water_surface_fog_far.far_value = far_value;
    water_surface_fog_near = near_value;
    inv = 1.0f / (far_distance - near_distance);
    water_surface_fog_far.slope = (far_value - near_value) * D_0023CA60[0] * inv;
    water_surface_fog_offset = (near_value * far_distance - far_value * near_distance) * inv;
}
