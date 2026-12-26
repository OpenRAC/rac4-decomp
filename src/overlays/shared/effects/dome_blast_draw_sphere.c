/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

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
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(root);
}

typedef struct {
    u8 pad00[0x2C];
    s32 damage_timer;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} HeroMoby;

typedef struct {
    u8 pad00[0x2EF0];
    HeroMoby *moby;
} Hero;

extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 math_atan2(f32, f32);
extern void dome_blast_draw_arc_band(vu0_q *, vu0_q *, f32, f32, f32, f32, s32, s32, f32, f32);
extern Hero *current_hero;
extern f32 dome_blast_sphere_first_spin_angle, dome_blast_sphere_second_spin_angle, dome_blast_sphere_third_spin_angle, dome_blast_sphere_fourth_spin_angle, dome_blast_sphere_fifth_spin_angle;
f32 dome_blast_sphere_sixth_spin_angle = 0.0f;
f32 dome_blast_sphere_radius = 0.0f;
s32 blast_band_texture = 0x2A;
extern f32 dome_blast_band_phase;
extern f32 dome_blast_top_band_angle, dome_blast_upper_band_angle, dome_blast_equator_band_angle, dome_blast_lower_band_angle, dome_blast_bottom_band_angle, dome_blast_middle_band_angle;

/* Turns an angle by a step, wrapped by `angle_add`. */
static __inline__ void turn_by(f32 *angle, f32 step) {
    *angle = angle_add(*angle, step);
}

/* Draws the growing blast as six spinning arc bands facing from the hero to the blast, with
   alpha from the pvar value at +0x2C. */
void dome_blast_draw_sphere(Moby *moby) {
    vu0_q matrix[4];
    f32 rotation[4];
    vu0_q difference;
    Vars *vars = moby->vars;
    s32 color;

    turn_by(&dome_blast_sphere_first_spin_angle, rand_range(-1.0f, -2.0f) * 0.01745329238474369f);
    turn_by(&dome_blast_sphere_fourth_spin_angle, rand_range(-2.0f, -4.0f) * 0.01745329238474369f);
    turn_by(&dome_blast_sphere_second_spin_angle, rand_range(-1.0f, -3.0f) * 0.01745329238474369f);
    turn_by(&dome_blast_sphere_fifth_spin_angle, rand_range(-3.0f, -5.0f) * 0.01745329238474369f);
    turn_by(&dome_blast_sphere_third_spin_angle, rand_range(-1.0f, -3.0f) * 0.01745329238474369f);
    turn_by(&dome_blast_sphere_sixth_spin_angle, rand_range(-1.0f, -4.0f) * 0.01745329238474369f);
    difference = vu0_sub_xyz(moby->position, current_hero->moby->position);
    rotation[0] = 0.0f;
    rotation[1] = math_atan2(length_xy(difference), vec_z(difference)) + -0.3490658402442932f;
    rotation[2] = math_atan2(vec_x(difference), vec_y(difference));
    rotation[3] = 1.0f;
    euler_basis(matrix, rotation);
    vu0_store_unit(&matrix[3]);
    color = ((vars->damage_timer * 6) << 24) | 0x204080;
    dome_blast_top_band_angle = angle_add(dome_blast_top_band_angle, 0.296705961227417f);
    dome_blast_draw_arc_band(&moby->position, matrix, dome_blast_top_band_angle, (dome_blast_sphere_radius * 0.75f) * 0.2f, 25.0f, 35.0f, blast_band_texture, color, dome_blast_band_phase, 180.0f);
    dome_blast_upper_band_angle = angle_add(dome_blast_upper_band_angle, 0.3839724361896515f);
    dome_blast_draw_arc_band(&moby->position, matrix, dome_blast_upper_band_angle, (dome_blast_sphere_radius * 0.85f) * 0.2f, 10.0f, 20.0f, blast_band_texture, color, dome_blast_band_phase, 180.0f);
    dome_blast_equator_band_angle = angle_add(dome_blast_equator_band_angle, 0.4712388813495636f);
    dome_blast_draw_arc_band(&moby->position, matrix, dome_blast_equator_band_angle, dome_blast_sphere_radius * 0.2f, -2.0f, 7.0f, blast_band_texture, color, dome_blast_band_phase, 180.0f);
    dome_blast_lower_band_angle = angle_add(dome_blast_lower_band_angle, 0.5061454772949219f);
    dome_blast_draw_arc_band(&moby->position, matrix, dome_blast_lower_band_angle, (dome_blast_sphere_radius * 0.9f) * 0.2f, -5.0f, -10.0f, blast_band_texture, color, dome_blast_band_phase, 180.0f);
    dome_blast_bottom_band_angle = angle_add(dome_blast_bottom_band_angle, 0.45378559827804565f);
    dome_blast_draw_arc_band(&moby->position, matrix, dome_blast_bottom_band_angle, (dome_blast_sphere_radius * 0.85f) * 0.2f, -12.0f, -18.0f, blast_band_texture, color, dome_blast_band_phase, 180.0f);
    dome_blast_middle_band_angle = angle_add(dome_blast_middle_band_angle, 0.3839724361896515f);
    dome_blast_draw_arc_band(&moby->position, matrix, dome_blast_middle_band_angle, (dome_blast_sphere_radius * 0.75f) * 0.2f, 5.0f, 15.0f, blast_band_texture, color, dome_blast_band_phase, 180.0f);
}
