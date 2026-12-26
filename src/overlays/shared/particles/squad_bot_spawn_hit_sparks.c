/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x6AE];
    s16 f6AE;
} Vars;

typedef struct {
    f32 x, y, z, w;
    u8 pad10[0xAC - 0x10];
    Vars *pvars;
} Moby;

extern s32 draw_callbacks;
extern s32 color_mix(s32, s32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern void moby_set_tint(void *, s32, s32, s32);
extern s32 moby_get_random_surface_points(void *, vu0_q *, s32, s32);
extern s32 particle_spawn_type2(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);
extern void squad_bot_hit_glows_draw(Moby *);
extern vu0_q squad_bot_get_muzzle_position(Moby *, s32);

/* The distance of two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q weight, d;

    d = vu0_sub_xyz(a, b);
    weight = vu0_ones();
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(d, d), weight), saved));
}

/* Sets the w lane of a vector in place. */
static __inline__ void set_w(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

/* Sparks where an object is hit: all over the target when it bursts, else four that fly from the muzzle to it. */
void squad_bot_spawn_hit_sparks(Moby *moby, Moby *target) {
    Vars *vars = moby->pvars;
    vu0_q spots[60];
    s32 i;
    s32 n;
    s32 j;

    for (n = 59; n != -1; n--)
        ;
    if (vars->f6AE == 1) {
        vu0_q way, slowing, origin;

        moby_set_tint(target, 1, 0x80808080, 0);
        origin = vu0_pack(vu0_xy_floats(moby->x * 0.0009765625f, moby->y * 0.0009765625f), vu0_z_float(moby->z * 0.0009765625f));
        moby_get_random_surface_points(target, spots, 60, -1);
        for (j = 0; j < 60; j++) {
            s32 rise = rand_int(1, 1);
            s32 stay = rand_int(0x28, 0x50) >> 1;
            s32 fall = rand_int(0x1E, 0x3C) >> 1;
            f32 speed = rand_range(2.0f, 4.0f) * 0.016666668f;
            s32 color;

            way = vu0_resize_copy(vu0_sub_xyz(spots[j], origin), speed);
            way = vu0_set_w(way, vu0_w_bits(0x3DCCCCCD));
            slowing = way;
            slowing = vu0_set_w(slowing, vu0_w_bits(0x3E99999A));
            color = color_mix(0x80800000, 0x80806060, rand_range(0.0f, 1.0f));
            particle_spawn_type2(&spots[j], &way, &slowing, color, color, rise, stay, fall, 0x1003E);
        }
    } else {
        vu0_q center;

        moby_get_random_surface_points(target, spots, 4, -1);
        center = squad_bot_get_muzzle_position(moby, 0);
        for (i = 0; i < 4; i++) {
            vu0_q way, slowing;
            s32 rise = rand_int(1, 1);
            s32 stay = rand_int(0x28, 0x50);
            s32 fall = rand_int(0x1E, 0x3C);
            f32 length = distance(spots[i], center);
            f32 speed = length / (rise + (stay >> 1) + 1);
            f32 inverse = 1.0f / length;
            s32 color;

            way = vu0_scale_xyz(vu0_scale_xyz(vu0_sub_xyz(spots[i], center), vu0_float_x(speed)), vu0_float_x(inverse));
            set_w(&way, vu0_w_bits(0x3DCCCCCD));
            slowing = 0;
            set_w(&slowing, vu0_w_bits(0x3E99999A));
            color = color_mix(0x80800000, 0x80806060, rand_range(0.0f, 1.0f));
            particle_spawn_type2(&center, &way, &slowing, color, color, rise, stay, fall, 0x1003E);
        }
        callback_list_append(&draw_callbacks, squad_bot_hit_glows_draw, moby);
    }
}
