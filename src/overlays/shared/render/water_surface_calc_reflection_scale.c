#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/shared/Type1.c (func_L02_003102A8). */
typedef struct Foo_003102A8 {
    u8 pad30[0x30];
    u8 b30;
    u8 b31;
    u8 b32;
    u8 pad33[0x15];
    f32 f48;
} Foo_003102A8;

extern f32 D_0022358C;
extern f32 D_00223590;

/* Computes the reflection scale of a water surface from its brightest color channel and its
   height value. */
void water_surface_calc_reflection_scale(Foo_003102A8 *surface) {
    Foo_003102A8 *p;
    f32 f2;
    u32 b;
    u32 c;
    u32 brightest;

    p = surface;
    D_0022358C = 1.0f;
    brightest = p->b30;
    b = p->b31;
    c = p->b32;
    if (brightest < b) {
        brightest = b;
    }
    if (brightest < c) {
        brightest = c;
    }
    if (brightest >= 0x80) {
        f2 = (f32)(u32)(0xFF - brightest);
        D_0022358C = D_0022358C * (f2 * 0.0078125f);
    }
    D_0022358C = D_0022358C * (p->f48 / D_00223590);
}
