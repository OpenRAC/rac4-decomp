/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"


typedef struct {
    u8 pad0[0x28];
    f32 scale;
    s32 timer;
} Vars421B00;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars421B00 *vars;
} Moby421B00;

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec421B00;

typedef struct {
    f32 angle;
} Spin;
s32 blast_arc_texture_id_l01 = 0x2A;
s32 blast_arc_texture = 0x3F;
f32 blast_flare_rotation_l01 = 0.0f;
f32 blast_second_flare_rotation_l01 = 1.5707964f;
f32 D_L01_0022114C = 3.1415927f;
f32 blast_inner_glow_rotation_l01 = 0.0f;
f32 blast_outer_glow_rotation_l01 = 0.0f;
Spin D_L01_00221158 = { 0.0f };

extern f32 arc_scroll_phase;
typedef struct {
    f32 angle;
} Ring;
extern Ring D_00223B50;
extern Ring D_00223B54;
extern Ring D_00223B58;
extern Ring D_00223B5C;
extern Ring D_00223B60;
extern Ring D_00223B64;
extern Ring blast_top_arc_angle;
extern Ring blast_upper_arc_angle;
extern Ring blast_equator_arc_angle;
extern Ring blast_lower_arc_angle;
extern Ring blast_bottom_arc_angle;
extern Ring blast_middle_arc_angle;
extern s32 draw_camera;
extern u8 *current_hero;

extern f32 rand_range(f32 low, f32 high);
extern f32 angle_add(f32 angle, f32 step);
extern f32 math_atan2(f32 x, f32 y);
extern void draw_billboard(const f32 *position, s32 texture, u32 color, s32 style,
                          f32 size, f32 depth, f32 rotation);
extern void draw_two_layer_billboard(void *, const f32 *, s32, s32, u32,
                          f32, f32, f32, f32, f32, f32, s32);
extern void draw_distortion_quad(const f32 *, s32, f32, f32, f32, f32);
extern void draw_oriented_arc(void *, vu0_q *, f32, f32, f32, f32, s32, s32, f32, f32);

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    saved[1] = vu0_sqrt_slot_x(vu0_sum_xy(vu0_square(v)), &saved[0]);
    return vu0_read_x(saved[1]);
}

/* A matrix without a position, from three angles. */
static __inline__ void euler_matrix(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    vu0_q lanes;
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz;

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
    m[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    {
        register f32 sxsy __asm__("$f2") = sx * sy; /* FAKEMATCH: a pin; local-alloc gives the two sums of this row the registers $f1 and $f2 the other way round. */

        m[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    }
    m[2] = vu0_join(vu0_quad_floats((cx * sy) * cz + sx * sz, -cz * sx + (cx * sy) * sz), vu0_z_and_zero(cx * cy));
    vu0_store_unit(&m[3]);
}

/* Draws the blast: eight flare sprites, three masked discs, two lens quads and twelve rings. */
void blast_draw(Moby421B00 *moby) {
    vu0_q matrix[4];
    Vec421B00 rotation;
    Vars421B00 *vars = moby->vars;
    const f32 *position = (const f32 *)&moby->position;
    u32 color;
    u32 color2;

    blast_flare_rotation_l01 = angle_add(blast_flare_rotation_l01, rand_range(-1.0f, -2.0f) * 0.017453292f);
    blast_inner_glow_rotation_l01 = angle_add(blast_inner_glow_rotation_l01, rand_range(-2.0f, -4.0f) * 0.017453292f);
    blast_second_flare_rotation_l01 = angle_add(blast_second_flare_rotation_l01, rand_range(-1.0f, -3.0f) * 0.017453292f);
    blast_outer_glow_rotation_l01 = angle_add(blast_outer_glow_rotation_l01, rand_range(-3.0f, -5.0f) * 0.017453292f);
    D_L01_0022114C = angle_add(D_L01_0022114C, rand_range(-1.0f, -3.0f) * 0.017453292f);
    D_L01_00221158.angle = angle_add(D_L01_00221158.angle, rand_range(-1.0f, -4.0f) * 0.017453292f);

    draw_billboard(position, 0x49, 0x7F400505, 0, vars->scale * 1.2f, 0.01f, blast_outer_glow_rotation_l01);
    draw_billboard(position, 0x49, 0x7F200505, 0, vars->scale * 1.1f, 0.01f, -D_L01_00221158.angle);
    draw_billboard(position, 0x49, 0x7F400505, 0, vars->scale * 0.9f, 0.01f, blast_inner_glow_rotation_l01);
    draw_billboard(position, 0x49, 0x7F200505, 0, vars->scale, 0.01f, -blast_inner_glow_rotation_l01);
    draw_billboard(position, 0x4A, 0x7F400505, 0, vars->scale * 1.2f, 0.01f, -blast_outer_glow_rotation_l01);
    draw_billboard(position, 0x4A, 0x7F200505, 0, vars->scale * 1.1f, 0.01f, D_L01_00221158.angle);
    draw_billboard(position, 0x4A, 0x7F400505, 0, vars->scale * 0.9f, 0.01f, -blast_inner_glow_rotation_l01);
    draw_billboard(position, 0x4A, 0x7F200505, 0, vars->scale, 0.01f, blast_inner_glow_rotation_l01);
    draw_two_layer_billboard(&draw_camera, position, 0x47, 0x48, 0x353200FF, vars->scale * 1.4f, 1.0f, 1.0f,
                  blast_flare_rotation_l01, -blast_inner_glow_rotation_l01, 0.0f, 1);
    draw_two_layer_billboard(&draw_camera, position, 0x47, 0x48, 0x35204080, vars->scale * 1.4f, 1.0f, 1.0f,
                  -blast_second_flare_rotation_l01, blast_outer_glow_rotation_l01, 0.05f, 1);
    draw_two_layer_billboard(&draw_camera, position, 0x47, 0x48, 0x3520207F, vars->scale * 1.4f, 1.0f, 1.0f,
                  D_L01_0022114C, -D_L01_00221158.angle, 0.1f, 1);
    draw_distortion_quad(position, 0x36, vars->scale * 2.1f, 0.0f, blast_outer_glow_rotation_l01, 0.8f);
    draw_distortion_quad(position, 0x36, vars->scale * 2.1f, 0.0f, -blast_outer_glow_rotation_l01, 0.8f);

    {
        vu0_q d;

        d = vu0_sub_xyz(moby->position, *(vu0_q *)(*(u8 **)(current_hero + 0x2EF0) + 0x10));
        rotation.x = 0.0f;
        rotation.y = math_atan2(length_xy(d), vec_z(d)) + -0.34906584f;
        rotation.z = math_atan2(vec_x(d), vec_y(d));
        rotation.w = 1.0f;
    }
    euler_matrix(matrix, &rotation.x);

    color = ((vars->timer * 6) << 24) | 0x204080;
    D_00223B50.angle = angle_add(D_00223B50.angle, 0.29670596f);
    draw_oriented_arc(&moby->position, matrix, D_00223B50.angle, vars->scale * 1.5f, 25.0f, 35.0f, blast_arc_texture_id_l01, color, arc_scroll_phase, 180.0f);
    D_00223B54.angle = angle_add(D_00223B54.angle, 0.38397244f);
    draw_oriented_arc(&moby->position, matrix, D_00223B54.angle, vars->scale * 1.7f, 10.0f, 20.0f, blast_arc_texture_id_l01, color, arc_scroll_phase, 180.0f);
    D_00223B58.angle = angle_add(D_00223B58.angle, 0.47123888f);
    draw_oriented_arc(&moby->position, matrix, D_00223B58.angle, vars->scale + vars->scale, -2.0f, 7.0f, blast_arc_texture_id_l01, color, arc_scroll_phase, 180.0f);
    D_00223B5C.angle = angle_add(D_00223B5C.angle, 0.5061455f);
    draw_oriented_arc(&moby->position, matrix, D_00223B5C.angle, vars->scale * 1.8f, -5.0f, -10.0f, blast_arc_texture_id_l01, color, arc_scroll_phase, 180.0f);
    D_00223B60.angle = angle_add(D_00223B60.angle, 0.4537856f);
    draw_oriented_arc(&moby->position, matrix, D_00223B60.angle, vars->scale * 1.7f, -12.0f, -18.0f, blast_arc_texture_id_l01, color, arc_scroll_phase, 180.0f);
    D_00223B64.angle = angle_add(D_00223B64.angle, 0.38397244f);
    draw_oriented_arc(&moby->position, matrix, D_00223B64.angle, vars->scale * 1.5f, 5.0f, 15.0f, blast_arc_texture_id_l01, color, arc_scroll_phase, 180.0f);
    color2 = ((vars->timer * 7) << 24) | 0x108080;
    blast_top_arc_angle.angle = angle_add(blast_top_arc_angle.angle, 0.12217305f);
    draw_oriented_arc(&moby->position, matrix, blast_top_arc_angle.angle, vars->scale * 1.5f, 25.0f, 35.0f, blast_arc_texture, color2, arc_scroll_phase, 90.0f);
    blast_upper_arc_angle.angle = angle_add(blast_upper_arc_angle.angle, 0.20943952f);
    draw_oriented_arc(&moby->position, matrix, blast_upper_arc_angle.angle, vars->scale * 1.7f, 10.0f, 20.0f, blast_arc_texture, color2, arc_scroll_phase, 90.0f);
    blast_equator_arc_angle.angle = angle_add(blast_equator_arc_angle.angle, 0.29670596f);
    draw_oriented_arc(&moby->position, matrix, blast_equator_arc_angle.angle, vars->scale + vars->scale, -2.0f, 7.0f, blast_arc_texture, color2, arc_scroll_phase, 90.0f);
    blast_lower_arc_angle.angle = angle_add(blast_lower_arc_angle.angle, 0.33161256f);
    draw_oriented_arc(&moby->position, matrix, blast_lower_arc_angle.angle, vars->scale * 1.8f, -5.0f, -10.0f, blast_arc_texture, color2, arc_scroll_phase, 90.0f);
    blast_bottom_arc_angle.angle = angle_add(blast_bottom_arc_angle.angle, 0.27925268f);
    draw_oriented_arc(&moby->position, matrix, blast_bottom_arc_angle.angle, vars->scale * 1.7f, -12.0f, -18.0f, blast_arc_texture, color2, arc_scroll_phase, 90.0f);
    blast_middle_arc_angle.angle = angle_add(blast_middle_arc_angle.angle, 0.20943952f);
    draw_oriented_arc(&moby->position, matrix, blast_middle_arc_angle.angle, vars->scale * 1.5f, 5.0f, 15.0f, blast_arc_texture, color2, arc_scroll_phase, 90.0f);
}
