/* cflags: -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count;
extern s32 D_00221388;
extern f32 lerp_float_pal(f32, f32, f32);
extern void moby_joint_world_matrix_pal(void *, s32, vu0_q *);
extern s32 color_mix_pal(s32, s32, f32);
extern void tube_draw(s32 *, vu0_q *, s32, s32, s32, s32, f32);

static inline vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static inline void scale_to(vu0_q *out, const vu0_q *v, f32 k) {
    *out = vu0_scale_xyz(*v, vu0_float_x(k));
}

static inline void sub_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

/* Draws the flame layers behind the three engines of the object: two at the sides, one in the middle. */
void ship_draw_engine_flames(u8 *moby) {
    vu0_q m[4];
    vu0_q q[4];
    vu0_q nozzle[1];
    f32 scroll, side_mul, len_mul, alpha_mul;
    s32 i, j, color;

    scroll = (f32)(game_frame_count % 5) / 5.0f;
    side_mul = lerp_float_pal(1.0f, 1.0f, 1.0f);
    len_mul = lerp_float_pal(0.0f, 1.0f, 1.0f);
    alpha_mul = lerp_float_pal(1.0f, 1.0f, 1.0f);
    moby_joint_world_matrix_pal(moby, 0, m);
    for (i = 0; i < 3; i++) {
        moby_joint_world_matrix_pal(moby, 0, m);
        nozzle[0] = vu0_turn4(join(vu0_pair_const_q(0xC0000000, 0xBFB9999A), vu0_pair_const_q(0xBFA00000, 0)), m);
        m[3] = vu0_add_xyz(m[3], nozzle[0]);
        for (j = 0; j < 4; j++) {
            s32 odd = i & 1;
            f32 flame_age, length, side;

            flame_age = (f32)((game_frame_count + j * 2) % 8) / 8.0f;
            if ((u8)odd) {
                flame_age += 0.5f;
                if (1.0f < flame_age) flame_age -= 1.0f;
            }
            flame_age *= flame_age;
            side = (flame_age * -0.32f + 0.4f) * side_mul;
            length = flame_age * 3.2f * len_mul + 0.8f;
            color = color_mix_pal(0x80406080, 0xD0204080, flame_age);
            color = (color & 0xFFFFFF) | ((s32)((f32)((u32)(color & 0xFF000000) >> 24) * alpha_mul) << 24);
            scale_to(&q[0], &m[2], side);
            scale_to(&q[1], &m[1], side);
            scale_to(&q[2], &m[0], length);
            sub_to(&q[3], &m[3], &q[2]);
            tube_draw(&D_00221388, q, 0x15, color, 5, 1, scroll + flame_age + (f32)odd * 0.5f);
        }
    }
    for (i = 0; i < 3; i++) {
        moby_joint_world_matrix_pal(moby, 0, m);
        nozzle[0] = vu0_turn4(join(vu0_pair_const_q(0xC0000000, 0x3FB9999A), vu0_pair_const_q(0xBFA00000, 0)), m);
        m[3] = vu0_add_xyz(m[3], nozzle[0]);
        for (j = 0; j < 4; j++) {
            s32 odd = i & 1;
            f32 flame_age, length, side;

            flame_age = (f32)((game_frame_count + j * 2) % 8) / 8.0f;
            if ((u8)odd) {
                flame_age += 0.5f;
                if (1.0f < flame_age) flame_age -= 1.0f;
            }
            flame_age *= flame_age;
            side = (flame_age * -0.32f + 0.4f) * side_mul;
            length = flame_age * 3.2f * len_mul + 0.8f;
            color = color_mix_pal(0x80406080, 0xD0204080, flame_age);
            color = (color & 0xFFFFFF) | ((s32)((f32)((u32)(color & 0xFF000000) >> 24) * alpha_mul) << 24);
            scale_to(&q[0], &m[2], side);
            scale_to(&q[1], &m[1], side);
            scale_to(&q[2], &m[0], length);
            sub_to(&q[3], &m[3], &q[2]);
            tube_draw(&D_00221388, q, 0x15, color, 5, 1, scroll + flame_age + (f32)odd * 0.5f);
        }
    }
    for (i = 0; i < 3; i++) {
        moby_joint_world_matrix_pal(moby, 0, m);
        nozzle[0] = vu0_turn4(join(vu0_pair_const_q(0xC0000000, 0), vu0_pair_const_q(0x40900000, 0)), m);
        m[3] = vu0_add_xyz(m[3], nozzle[0]);
        for (j = 0; j < 4; j++) {
            s32 odd = i & 1;
            f32 flame_age, length, side;

            flame_age = (f32)((game_frame_count + j * 2) % 8) / 8.0f;
            if ((u8)odd) {
                flame_age += 0.5f;
                if (1.0f < flame_age) flame_age -= 1.0f;
            }
            flame_age *= flame_age;
            side = (flame_age * -0.32f + 0.4f) * side_mul;
            length = flame_age * 3.2f * len_mul + 0.8f;
            color = color_mix_pal(0x80406080, 0xD0204080, flame_age);
            color = (color & 0xFFFFFF) | ((s32)((f32)((u32)(color & 0xFF000000) >> 24) * alpha_mul) << 24);
            scale_to(&q[0], &m[2], side);
            scale_to(&q[1], &m[1], side);
            scale_to(&q[2], &m[0], length);
            sub_to(&q[3], &m[3], &q[2]);
            tube_draw(&D_00221388, q, 0x15, color, 5, 1, scroll + flame_age + (f32)odd * 0.5f);
        }
    }
}
