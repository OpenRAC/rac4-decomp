/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x4E];
    u8 f4E;
    u8 pad4F[0x60 - 0x4F];
    u32 colors[4];
    u8 pad70[0xD0 - 0x70];
    u8 trail[0x10];
    vu0_q place;
    u8 padF0[0x30];
    vu0_q end;
} MissileDrawVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 mode_flags;
    u8 pad36[0xAC - 0x36];
    MissileDrawVars *vars;
} Moby;

typedef struct {
    u8 pad0[0x40];
    f32 sizes[2][2];
} Look;

typedef struct {
    vu0_q f0;
    u8 pad10[0x460];
} CameraVectors;

extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 camera_test_segment_in_view(void *, vu0_q, vu0_q, f32, f32);
extern void ribbon_draw(void *, void *, s32, void *, f32);
extern s32 current_view;
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    f32 (*texcoords)[2];
} quad_colors;
extern s32 draw_camera;
extern vu0_q camera_position;
extern CameraVectors D_00230450[];
extern Look missile_ribbon_style;
extern vu0_q unit_square_corners[];
extern u8 strip_texcoord_sets[];

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* The quaternion of a turn around a unit axis, from half the angle. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 half) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(half, vf15);

    return vu0_sub_y_w(vu0_axis_xyz(axis, lanes), vu0_clear(), lanes);
}

/* A point turned and moved by a matrix. */
static __inline__ void transform(vu0_q *out, const vu0_q *point, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*point, m);
    *out = r[0];
}

/* A vector scaled to a length, taken by value; a zero vector stays zero. */
static __inline__ vu0_q resize_value(vu0_q v, f32 length, s32 *acc) {
    vu0_q out, r, product, weight, sum, scale, saved[2];
    s32 word, state;

    weight = vu0_ones();
    product = vu0_mul(v, v);
    word = vu0_word(length);
    sum = vu0_sum_acc(product, weight, *acc);
    scale = vu0_word_x(word);
    r = v;
    vu0_rsqrt_by(scale, sum, state);
    saved[0] = sum;
    if (vu0_low_word(sum)) {
        vu0_resize_product(out, r, state);
    } else {
        out = vu0_clear_xyz(v);
    }
    return out;
}

/* Turns a vector by the quaternion of half a turn. */
static __inline__ void turn_by(vu0_q *v, const vu0_q *quat, s32 *acc) {
    *v = vu0_spin_acc(*v, vu0_scale(*quat, vu0_root2_x()), *acc);
}

/* The same for the first turn, right behind the cross products. */
static __inline__ void turn_first(vu0_q *v, const vu0_q *quat, s32 *acc) {
    *v = vu0_spin_on_acc(*v, vu0_scale(*quat, vu0_root2_x()), *acc);
}

/* Draws a square at a point, turned to the camera and by a random angle. */
static __inline__ void draw_square(const vu0_q *position, f32 size, f32 angle) {
    vu0_q m[4];
    f32 distance = size * 0.5f;
    s32 i;
    vu0_q way, across, top, quat, side, high;
    s32 acc;

    way = vu0_sub_xyz(camera_position, *position);
    vu0_normalize(&way);
    quat = axis_quat(way, angle * 0.5f);
    across = vu0_cross_acc(way, D_00230450[current_view].f0, way, acc); top = vu0_cross_acc(across, way, across, acc);
    turn_first(&way, &quat, &acc);
    turn_by(&across, &quat, &acc);
    turn_by(&top, &quat, &acc);
    side = across = resize_value(across, size, &acc);
    top = vu0_resize_at_acc(&top, size, &acc);
    high = top;
    top = vu0_resize_at_acc(&way, distance, &acc);
    across = vu0_add_xyz(top, *position);
    m[3] = vu0_set_w(across, vu0_unit_r());
    m[1] = side;
    m[2] = high;
    m[0] = way;
    for (i = 0; i < 4; i++) {
        transform(&quad_corners[i], &unit_square_corners[i], m);
    }
    draw_buffers_submit_quad(&quad_corners, 1);
}

/* Gives the four corners one colour. */
static __inline__ void set_colors(u32 color) {
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
}

/* FAKEMATCH: the disc saves $s0, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void missile_draw(Moby *moby) __attribute__((register_precision(s0, 128)));

/* Draws a shot: its trail once it moves, and at five of its states two flickering squares of light in its own colours. */
void missile_draw(Moby *moby) {
    MissileDrawVars *vars = moby->vars;
    f32 size;

    if (vars == 0 || moby == 0 || moby->state == 0xFE || moby->state == 0xFD || (moby->mode_flags & 2)) {
        return;
    }
    if (camera_test_segment_in_view(&draw_camera, vars->place, vars->end, 128.0f, 5.0f) == -1) {
        return;
    }
    if (vars->f4E == 0) {
        ribbon_draw(&draw_camera, vars->trail, 2, &missile_ribbon_style, 1.0f);
    }
    if (moby->state == 1 || moby->state == 3 || moby->state == 4 || moby->state == 6 || moby->state == 10) {
        gs_set_texture(&quad_corners, 0x31);
        gs_set_blend_mode(&quad_corners, 0, 1, 1);
        copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
        set_colors(vars->colors[0]);
        size = rand_range(missile_ribbon_style.sizes[0][0], missile_ribbon_style.sizes[0][1]);
        size += size;
        draw_square(&vars->place, size, rand_angle());
        set_colors(vars->colors[2]);
        size *= rand_range(missile_ribbon_style.sizes[1][0], missile_ribbon_style.sizes[1][1]);
        draw_square(&vars->place, size, rand_angle());
    }
}
