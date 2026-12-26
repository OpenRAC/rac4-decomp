/* cflags: -mvu0-use-vf0-vf2 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 pad0[0x28];
    f32 size;
    s32 alpha;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x2EF0];
    Moby *moby;
} Hero;

f32 blast_ball_radius = 0;
s32 blast_arc_texture_id = 0x2A;
f32 blast_flare_rotation = 0;
f32 blast_second_flare_rotation = 1.5707964f;
f32 D_0022114C = 3.1415927f;
f32 blast_inner_glow_rotation = 0;
f32 blast_outer_glow_rotation = 0;
struct { f32 v; } D_00221158 = {0};
extern Hero *current_hero;
extern f32 arc_scroll_phase;
extern f32 D_00223B50;
extern f32 D_00223B54;
extern f32 D_00223B58;
extern f32 D_00223B5C;
extern f32 D_00223B60;
extern f32 D_00223B64;

extern void draw_billboard(vu0_q *, s32, u32, s32, f32, f32, f32);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);
extern void draw_oriented_arc(vu0_q *, vu0_q *, f32, f32, f32, f32, s32, s32, f32, f32);

/* The rotation matrix of three angles. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes, xy;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    m[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    m[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
    vu0_store_unit(&m[3]);
}

/* The length of v's x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* Draws the ball of an eruptor shot: it turns six angles by random steps, draws six sprites at the ball's position,
 * and draws six rings that face the hero. */
void eruptor_shot_draw_ball(Moby *moby) {
    vu0_q matrix[4];
    Vec4 angles;
    Vars *vars = moby->vars;
    vu0_q *position = &moby->position;
    vu0_q difference;
    s32 color;

    blast_flare_rotation = angle_add(blast_flare_rotation, rand_range(-1.0f, -2.0f) * 0.017453292f);
    blast_inner_glow_rotation = angle_add(blast_inner_glow_rotation, rand_range(-2.0f, -4.0f) * 0.017453292f);
    blast_second_flare_rotation = angle_add(blast_second_flare_rotation, rand_range(-1.0f, -3.0f) * 0.017453292f);
    blast_outer_glow_rotation = angle_add(blast_outer_glow_rotation, rand_range(-3.0f, -5.0f) * 0.017453292f);
    D_0022114C = angle_add(D_0022114C, rand_range(-1.0f, -3.0f) * 0.017453292f);
    D_00221158.v = angle_add(D_00221158.v, rand_range(-1.0f, -4.0f) * 0.017453292f);
    draw_billboard(position, 76, (vars->alpha << 26) | 0x200505, 0, blast_ball_radius * 1.2f, 0.01f, blast_outer_glow_rotation);
    draw_billboard(position, 76, (vars->alpha << 26) | 0xFF0032, 0, vars->size * 0.5f, 0.01f, -blast_inner_glow_rotation);
    draw_billboard(position, 76, (vars->alpha << 26) | 0x300505, 0, vars->size * 0.2f, 0.01f, blast_inner_glow_rotation);
    draw_billboard(position, 75, 0x2F204080, 0, vars->size * 0.6f, 0.01f, blast_outer_glow_rotation);
    draw_billboard(position, 57, ((vars->alpha * 7) << 24) | 0x2040FF, 1, vars->size * 3.0f, 0.01f, blast_flare_rotation);
    draw_billboard(position, 57, ((vars->alpha * 7) << 24) | 0x2040FF, 1, vars->size * 3.0f, 0.01f, blast_second_flare_rotation);

    difference = vu0_sub_xyz(moby->position, current_hero->moby->position);
    angles.x = 0.0f;
    angles.y = math_atan2(length_xy(difference), vec_z(difference)) + -0.34906584f;
    angles.z = math_atan2(vec_x(difference), vec_y(difference));
    angles.w = 1.0f;
    euler_basis(matrix, &angles.x);

    color = ((vars->alpha * 6) << 24) | 0x204080;
    D_00223B50 = angle_add(D_00223B50, 0.29670596f);
    draw_oriented_arc(&moby->position, matrix, D_00223B50, blast_ball_radius * 1.5f * 0.4f, 25.0f, 35.0f, blast_arc_texture_id, color, arc_scroll_phase, 180.0f);
    D_00223B54 = angle_add(D_00223B54, 0.38397244f);
    draw_oriented_arc(&moby->position, matrix, D_00223B54, blast_ball_radius * 1.7f * 0.4f, 10.0f, 20.0f, blast_arc_texture_id, color, arc_scroll_phase, 180.0f);
    D_00223B58 = angle_add(D_00223B58, 0.47123888f);
    draw_oriented_arc(&moby->position, matrix, D_00223B58, blast_ball_radius * 2.0f * 0.4f, -2.0f, 7.0f, blast_arc_texture_id, color, arc_scroll_phase, 180.0f);
    D_00223B5C = angle_add(D_00223B5C, 0.5061455f);
    draw_oriented_arc(&moby->position, matrix, D_00223B5C, blast_ball_radius * 1.8f * 0.4f, -5.0f, -10.0f, blast_arc_texture_id, color, arc_scroll_phase, 180.0f);
    D_00223B60 = angle_add(D_00223B60, 0.4537856f);
    draw_oriented_arc(&moby->position, matrix, D_00223B60, blast_ball_radius * 1.7f * 0.4f, -12.0f, -18.0f, blast_arc_texture_id, color, arc_scroll_phase, 180.0f);
    D_00223B64 = angle_add(D_00223B64, 0.38397244f);
    draw_oriented_arc(&moby->position, matrix, D_00223B64, blast_ball_radius * 1.5f * 0.4f, 5.0f, 15.0f, blast_arc_texture_id, color, arc_scroll_phase, 180.0f);
}
