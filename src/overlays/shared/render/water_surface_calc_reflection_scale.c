#include "common.h"
#include "names/level_02.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/shared/Type1.c (func_L02_003102A8). */
typedef struct WaterSurface {
    u8 pad30[0x30];
    u8 red;
    u8 green;
    u8 blue;
    u8 pad33[0x15];
    f32 f48;
} WaterSurface;

extern f32 water_surface_reflection_scale;
extern f32 water_surface_max_slope;

/* Computes the reflection scale of a water surface from its brightest color channel and its
   height value. */
void water_surface_calc_reflection_scale(WaterSurface *surface) {
    WaterSurface *p;
    f32 f2;
    u32 b;
    u32 c;
    u32 brightest;

    p = surface;
    water_surface_reflection_scale = 1.0f;
    brightest = p->red;
    b = p->green;
    c = p->blue;
    if (brightest < b) {
        brightest = b;
    }
    if (brightest < c) {
        brightest = c;
    }
    if (brightest >= 0x80) {
        f2 = (f32)(u32)(0xFF - brightest);
        water_surface_reflection_scale = water_surface_reflection_scale * (f2 * 0.0078125f);
    }
    water_surface_reflection_scale = water_surface_reflection_scale * (p->f48 / water_surface_max_slope);
}
