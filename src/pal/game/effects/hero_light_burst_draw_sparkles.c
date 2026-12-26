/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Object;

typedef struct {
    u8 pad0[0x2EF0];
    Object *object;
} Hero;

typedef struct {
    u8 pad0[0x1C];
    Hero *hero;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

f32 hero_light_burst_large_sparkle_size = 0.1375f;
f32 hero_light_burst_small_sparkle_size = 0.0275f;
extern vu0_q hero_light_burst_sparkle_points[];
extern s32 rand_int_pal(s32, s32);
extern u8 *particle_spawn_flat_ring(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern void up_vector_at(vu0_q *, vu0_q *, s32);

/* Draws a two-layer sparkle of random alpha at each of 25 points and moves the point down as the hero stands. */
void hero_light_burst_draw_sparkles(Moby *moby) {
    vu0_q zero;
    vu0_q fall;
    s32 color1;
    s32 color2;
    vu0_q *point;
    Vars *vars = moby->vars;
    s32 i;
    s32 alpha;
    u8 *particle;

    zero = vu0_zero_r();
    color1 = 0x7F2020;
    color2 = 0xFF4040;
    point = hero_light_burst_sparkle_points;
    for (i = 0; i < 25; i++) {
        alpha = rand_int_pal(0, 0x6F) << 24;
        particle = particle_spawn_flat_ring(point, 0xA, hero_light_burst_large_sparkle_size * 0.5f, hero_light_burst_large_sparkle_size, color1 | alpha, 0, 1, zero, 0.0f, 0);
        if (particle) {
            particle[9] = 0x74;
        }
        particle = particle_spawn_flat_ring(point, 0xA, hero_light_burst_small_sparkle_size * 0.5f, hero_light_burst_small_sparkle_size, color2 | alpha, 1, 1, zero, 0.0f, 0);
        if (particle) {
            particle[9] = 0x74;
        }
        up_vector_at(&vars->hero->object->position, &fall, 0);
        fall = vu0_resize_copy(fall, -0.004f);
        *point = vu0_add_xyz(*point, fall);
        point++;
    }
}
