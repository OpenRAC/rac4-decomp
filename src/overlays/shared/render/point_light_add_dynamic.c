/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"
#include "names/resident_data.h"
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
extern s32 *hero_count_ptr;
__asm__(".extern D_0021DDA4, 16");
extern Type1 D_002677C0[];
extern Type2 D_002676C0[];
extern char D_00267940[][0x400];
extern void func_00453630(void *, s32);
/* Adds a point light at pos with the given radius, packed color and intensity in the first free
   of eight slots; returns its index, or -1 when none is free or in split screen with two or more
   players. */
s32 point_light_add_dynamic(vu0_q *pos, s32 packed_color, f32 radius, f32 intensity)
{
    s32 i;
    Type1 *slot;
    Type2 *light;

    if (*hero_count_ptr >= 2)
        return -1;
    for (i = 0; i < 8; i++) {
        if (D_002677C0[i].f10 == 0)
            break;
    }
    if (i == 8)
        return -1;
    light = &D_002676C0[i];
    slot = &D_002677C0[i];
    {
        f32 r, g, b;
        vu0_q sphere;
        vu0_q hi, lo;
        sphere = vu0_set_w(*pos, vu0_w_float(radius));
        r = (f32)(packed_color & 0xFF) / 128.0f;
        g = (f32)((packed_color >> 8) & 0xFF) / 128.0f;
        b = (f32)((packed_color >> 16) & 0xFF) / 128.0f;
        hi = vu0_quad_floats(b, intensity);
        lo = vu0_quad_floats(r, g);
        light->f0 = vu0_join(lo, hi);
        light->f10 = sphere;
    }
    func_00453630(slot, 0x30);
    slot->f10 = 1;
    slot->f0C = D_00267940[i];
    return i;
}
