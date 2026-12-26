/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct {
    char pad0[0xC];
    void *indices;
    s32 active;
    char pad14[0x30 - 0x14];
} PointLightSlot;
typedef struct {
    vu0_q color;
    vu0_q sphere;
} PointLight;
extern s32 *hero_count_ptr;
__asm__(".extern D_0021DDA4, 16");
extern PointLightSlot point_light_slots[];
extern PointLight point_lights[];
extern char point_light_index_lists[][0x400];
extern void mem_clear_quadword_pairs(void *, s32);
/* Adds a point light at pos with the given radius and colour; returns its index or -1. */
s32 point_light_add(vu0_q *pos, f32 radius, f32 intensity, f32 r, f32 g, f32 b)
{
    s32 i;
    PointLightSlot *slot;
    PointLight *light;

    if (*hero_count_ptr >= 2)
        return -1;
    for (i = 0; i < 8; i++) {
        if (point_light_slots[i].active == 0)
            break;
    }
    if (i == 8)
        return -1;
    light = &point_lights[i];
    slot = &point_light_slots[i];
    {
        vu0_q sphere, hi, lo;

        sphere = vu0_set_w(*pos, vu0_w_float(radius));
        lo = vu0_quad_floats(r, g);
        hi = vu0_quad_floats(b, intensity);
        light->color = vu0_join(lo, hi);
        light->sphere = sphere;
    }
    mem_clear_quadword_pairs(slot, 0x30);
    slot->active = 1;
    slot->indices = point_light_index_lists[i];
    return i;
}
