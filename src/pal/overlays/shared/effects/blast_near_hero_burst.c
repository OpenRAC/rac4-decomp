/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "ee_color.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"
extern f32 rand_range(f32, f32);
extern s32 *hero_count_ptr;
typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x31F0 - 0xB0];
} HeroEntry;
extern HeroEntry hero_list[];
extern s32 color_cycle_get(s32);
extern void ring_effect_spawn(vu0_q, vu0_q, s32, u32, f32, f32, f32, f32, f32, f32);
/* When any hero is within 6 units of the position, emits a burst of 25 particles along the
   direction, orange or in the cycling color when the flag is set. */
void blast_near_hero_burst(vu0_q position, vu0_q direction, s32 cycle_color) {
    vu0_q v, origin;
    union {
        vu0_q vector;
        f32 value[4];
    } saved, root;
    f32 a = rand_range(1.06f, 1.085f);
    f32 b = rand_range(1.01f, 1.02f);
    s32 i, hero_near = 0;
    HeroEntry *hero;
    for (i = 0, hero = hero_list; i < *hero_count_ptr; i++, hero = &hero_list[i]) {
        origin = vu0_from_quad(position);
        v = vu0_sub_xyz(hero->position, origin);
        root.vector = vu0_sqrt_x(&saved.vector, vu0_reduce_xyz(vu0_square(v), vu0_ones()));
        if (vu0_read_x(root.vector) < 6.f)
            hero_near = 1;
    }
    if (hero_near) {
        u32 color = ee_rgb(255, 128, 64) | ee_alpha(127);
        if (cycle_color)
            color = color_cycle_get(127);
        ring_effect_spawn(position, direction, 25, color, 2.f, 2.f, 3.f, 1.f, a, b);
    }
}
