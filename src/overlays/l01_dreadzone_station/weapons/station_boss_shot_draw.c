/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    u8 pad4[0x450 - 4];
    u8 trail[0x10];
} BossShotVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 mode_flags;
    u8 pad36[0xAC - 0x36];
    BossShotVars *vars;
} Moby;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[4];
    u32 f18;
    u8 pad1C[0x20];
    s32 f3C;
} TrailStyle;

typedef struct {
    vu0_q f0;
    u8 pad10[0x460];
} Slot;

extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void trail_draw(void *, void *);
extern s32 current_view;
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    f32 (*texcoords)[2];
} quad_colors;
extern s32 draw_camera;
extern vu0_q camera_position;
extern Slot D_00230450[];
extern TrailStyle station_boss_shot_trail_style;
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

/* FAKEMATCH: the disc saves $s2, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void station_boss_shot_draw(Moby *moby) __attribute__((register_precision(s2, 128)));

/* Draws a shot: two flickering squares of light and its trail, or only the trail in its own colour. */
void station_boss_shot_draw(Moby *moby) {
    BossShotVars *vars = moby->vars;
    f32 size;

    if (vars == 0 || moby == 0 || moby->state == 0xFE || moby->state == 0xFD || (moby->mode_flags & 2)) {
        return;
    }
    station_boss_shot_trail_style.f10 = -0x7FC0;
    station_boss_shot_trail_style.f3C = -0x7FC0;
    station_boss_shot_trail_style.f18 = 0xFF8040;
    if (moby->state != 3) {
        gs_set_texture(&quad_corners, 0x31);
        gs_set_blend_mode(&quad_corners, 0, 1, 1);
        copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
        set_colors(0x90403020);
        size = rand_range(0.15f, 0.175f);
        size += size;
        draw_square(&moby->position, size, rand_angle());
        set_colors(0x90403020);
        size *= rand_range(2.0f, 3.0f);
        draw_square(&moby->position, size, rand_angle());
    } else {
        station_boss_shot_trail_style.f10 = (vars->f0 << 27) | 0xFF8040;
        station_boss_shot_trail_style.f3C = (vars->f0 << 27) | 0xFF8040;
        station_boss_shot_trail_style.f3C = (vars->f0 << 24) | 0xFF8040;
    }
    trail_draw(&draw_camera, vars->trail);
}
