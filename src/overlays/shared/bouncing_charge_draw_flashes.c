/* cflags: @divpad -mvu0-use-vf0-vf11 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* An object. */
typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

extern s32 game_frame_count;
extern vu0_q *quad_corners;
extern u32 *quad_colors;
extern s32 quad_uvs;
extern vu0_q camera_basis[];
extern u8 strip_texcoord_sets[];
extern vu0_q unit_square_corners[];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern void copy_aligned(s32, void *, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);

/* An address in a table. */
static __inline__ u32 address(u32 base, u32 offset) {
    return base + offset;
}

/* The quaternion of a turn around a unit axis, from half the angle. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 half) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(half, vf15);

    return vu0_sub_y_w(vu0_axis_xyz(axis, lanes), vu0_clear(), lanes);
}

/* A vector scaled by a number. */
static __inline__ vu0_q scaled(vu0_q v, f32 scale) {
    return vu0_scale_xyz(v, vu0_float_x(scale));
}

/* The camera's axes turned about the first one, two of them scaled, put a little in front of a point. */
static __inline__ void face(const vu0_q *position, vu0_q *out, f32 angle, f32 height, f32 width, f32 lift) {
    vu0_q quat = axis_quat(camera_basis[0], angle * 0.5f);
    vu0_q x, y, z;
    s32 acc;

    x = vu0_spin_acc(camera_basis[0], vu0_scale(quat, vu0_root2_x()), acc);
    y = vu0_spin_acc(camera_basis[1], vu0_scale(quat, vu0_root2_x()), acc);
    z = vu0_spin_acc(camera_basis[2], vu0_scale(quat, vu0_root2_x()), acc);
    y = scaled(y, width);
    z = scaled(z, height);
    {
        vu0_q in = x, front, r, product, ones, sum, scale;
        vu0_q saved[2];
        s32 bits, word, state;

        ones = vu0_ones();
        product = vu0_mul(in, in);
        word = vu0_word(-lift);
        sum = vu0_sum_acc(product, ones, acc);
        scale = vu0_word_x(word);
        r = in;
        vu0_rsqrt_by(scale, sum, state);
        saved[0] = sum;
        bits = vu0_low_word(sum);
        if (bits) {
            vu0_resize_product(front, r, state);
        } else {
            front = vu0_clear_xyz(in);
        }
        out[3] = vu0_set_w(vu0_add_xyz(front, *position), vu0_w_bits(0x3F800000));
    }
    out[1] = y;
    out[2] = z;
    out[0] = x;
}

/* Stores a corner, turned and moved by a matrix. */
static __inline__ void put(vu0_q *points, s32 i, vu0_q v, const vu0_q *m) {
    vu0_q point[1];

    point[0] = vu0_turn4(v, m);
    points[i] = point[0];
}

/* A colour with an opacity from 0 to 1. */
static __inline__ s32 faded(s32 color, f32 a) {
    return ((s32)(a * 255.0f) << 24) | color;
}

/* FAKEMATCH: the disc saves $s1, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void bouncing_charge_draw_flashes(Moby *moby) __attribute__((register_precision(s1, 128)));

/* Draws two flickering flashes that face the camera, one turned by chance and one that turns with time. */
void bouncing_charge_draw_flashes(Moby *moby) {
    vu0_q m[4];
    s32 i;
    f32 height, width, tall, wide;

    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    copy_aligned(quad_uvs, (void *)address((u32)strip_texcoord_sets, 0x60), 0x20);
    quad_colors[0] = faded(0xFF8040, rand_range(0.1f, 0.3f));
    quad_colors[1] = faded(0xFF8040, rand_range(0.1f, 0.3f));
    quad_colors[2] = faded(0xFF8040, rand_range(0.1f, 0.3f));
    quad_colors[3] = faded(0xFF8040, rand_range(0.1f, 0.3f));
    height = rand_range(1.0f, 1.5f);
    width = rand_range(1.0f, 1.5f);
    face(&moby->position, m, rand_angle(), height, width, 0.0f);
    for (i = 0; i < 4; i++) {
        put(quad_corners, i, unit_square_corners[i], m);
    }
    gs_set_texture(&quad_corners, 0x1B);
    draw_buffers_submit(&quad_corners, 4, 1, 1);
    quad_colors[0] = 0xFF40FF40;
    quad_colors[1] = 0xFF40FF40;
    quad_colors[2] = 0xFF40FF40;
    quad_colors[3] = 0xFF40FF40;
    tall = rand_range(0.2f, 0.5f);
    wide = rand_range(0.2f, 0.5f);
    face(&moby->position, m, (f32)(game_frame_count % 120 * 3) * 0.017453292f, tall, wide, 0.0f);
    for (i = 0; i < 4; i++) {
        put(quad_corners, i, unit_square_corners[i], m);
    }
    gs_set_texture(&quad_corners, 0x2A);
    draw_buffers_submit(&quad_corners, 4, 1, 1);
}
