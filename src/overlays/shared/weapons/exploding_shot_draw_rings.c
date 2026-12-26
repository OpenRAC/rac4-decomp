/* cflags: -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    f32 first_ring_angle;
    f32 second_ring_angle;
} ShotRingVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    ShotRingVars *pvars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern s32 quad_corners[2];
extern s32 draw_camera[2];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void matrix_make_rotation_x(vu0_q *, f32);
extern void ring_wobble_get_offsets(f32 *, f32 *, s32, s32);
extern u32 exploding_shot_ring_color_quarters(s32, u32);
extern u32 exploding_shot_ring_color_eighths(s32, u32);
extern void draw_surface_of_revolution(void *, vu0_q *, void (*)(f32 *, f32 *, s32, s32), u32 (*)(s32, u32), s32, s32, f32);

/* The product of two matrices of three rows, w cleared. */
static __inline__ void multiply(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    s32 acc;
    vu0_q x = vu0_turn_row_clear(a[0], b, acc);
    vu0_q y = vu0_turn_row_clear(a[1], b, acc);
    vu0_q z = vu0_turn_row_clear(a[2], b, acc);

    out[0] = x;
    out[1] = y;
    out[2] = z;
}

/* Draws the two rings of a moby, each turned by its own angle; the second one is wider and thinner. */
void exploding_shot_draw_rings(Moby *moby) {
    ShotRingVars *vars = moby->pvars;
    vu0_q turn[3];
    vu0_q first[4];
    vu0_q second[4];

    gs_set_texture(quad_corners, 0x16);
    gs_set_blend_mode(quad_corners, 1, 1, 1);
    matrix_make_rotation_x(turn, vars->first_ring_angle);
    multiply(first, turn, moby->basis);
    first[3] = moby->position;
    draw_surface_of_revolution(draw_camera, first, ring_wobble_get_offsets, exploding_shot_ring_color_quarters, 4, 0x10, 0.0f);
    matrix_make_rotation_x(turn, vars->second_ring_angle);
    multiply(second, turn, moby->basis);
    second[3] = moby->position;
    {
        vu0_q thin = vu0_const_x(0x3F666666);

        second[0] = vu0_scale_xyz(second[0], vu0_const_x(0x40000000));
        second[1] = vu0_scale_xyz(second[1], thin);
        second[2] = vu0_scale_xyz(second[2], thin);
    }
    draw_surface_of_revolution(draw_camera, second, ring_wobble_get_offsets, exploding_shot_ring_color_eighths, 4, 0x10, 0.0f);
}
