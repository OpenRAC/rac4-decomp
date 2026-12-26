/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct {
    char pad0[0xC];
    void *light;
    s32 in_use;
    char pad14[0x30 - 0x14];
} PointLightSlot;
typedef struct {
    vu0_q color;
    vu0_q sphere;
} PointLight;
extern s32 *hero_count_ptr;
__asm__(".extern D_0021DDA4, 16");
extern PointLightSlot dynamic_point_lights[];
extern PointLight dynamic_lights[];
extern char dynamic_point_light_buffers[][0x400];
extern void mem_clear_quadword_pairs(void *, s32);
/* Adds a point light at pos with the given radius, packed color and intensity in the first free
   of eight slots; returns its index, or -1 when none is free or in split screen with two or more
   players. */
s32 point_light_add_dynamic(vu0_q *pos, s32 packed_color, f32 radius, f32 intensity)
{
    s32 i;
    PointLightSlot *slot;
    PointLight *light;

    if (*hero_count_ptr >= 2)
        return -1;
    for (i = 0; i < 8; i++) {
        if (dynamic_point_lights[i].in_use == 0)
            break;
    }
    if (i == 8)
        return -1;
    light = &dynamic_lights[i];
    slot = &dynamic_point_lights[i];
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
        light->color = vu0_join(lo, hi);
        light->sphere = sphere;
    }
    mem_clear_quadword_pairs(slot, 0x30);
    slot->in_use = 1;
    slot->light = dynamic_point_light_buffers[i];
    return i;
}
