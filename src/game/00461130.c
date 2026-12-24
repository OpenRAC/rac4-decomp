/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
typedef struct {
    char pad0[0xC];
    void *f0C;
    s32 f10;
    char pad14[0x30 - 0x14];
} Type1;
typedef struct {
    vu0_q f0;
    vu0_q f10;
} Type2;
extern s32 *D_0021DDA4;
__asm__(".extern D_0021DDA4, 16");
extern Type1 D_0023F980[];
extern Type2 D_0023F880[];
extern char D_0023FB00[][0x400];
extern void func_00453630(void *, s32);
/* Adds a point light at pos with the given radius and colour; returns its index or -1. */
s32 func_00461130(vu0_q *pos, f32 radius, f32 intensity, f32 r, f32 g, f32 b)
{
    s32 i;
    Type1 *slot;
    Type2 *light;

    if (*D_0021DDA4 >= 2)
        return -1;
    for (i = 0; i < 8; i++) {
        if (D_0023F980[i].f10 == 0)
            break;
    }
    if (i == 8)
        return -1;
    light = &D_0023F880[i];
    slot = &D_0023F980[i];
    {
        vu0_q sphere, hi, lo;

        sphere = vu0_set_w(*pos, vu0_w_float(radius));
        lo = vu0_quad_floats(r, g);
        hi = vu0_quad_floats(b, intensity);
        light->f0 = vu0_join(lo, hi);
        light->f10 = sphere;
    }
    func_00453630(slot, 0x30);
    slot->f10 = 1;
    slot->f0C = D_0023FB00[i];
    return i;
}
