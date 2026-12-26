/* cflags: @divpad -mvu0-use-vf0-vf12 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x6A];
    u16 count;
} Moby;

extern vu0_q *D_L00_00222350;
extern u32 *D_L00_00222354;
extern s32 D_L00_00222358;
extern s32 game_frame_count;
extern vu0_q camera_basis[];
extern u8 strip_texcoord_sets_pal[];
extern vu0_q unit_square_corners_pal[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void draw_buffers_submit_quad_pal(void *, s32);
extern void copy_aligned(s32, void *, s32);
extern vu0_q squad_bot_get_muzzle_position(Moby *, s32);

/* An entry of a table of 0x20 byte entries. */
static __inline__ u8 *entry(u8 *table, s32 index) {
    return table + index * 0x20;
}

/* The quaternion of a turn around a unit axis, from half the angle. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 half) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(half, vf15);

    return vu0_sub_y_w(vu0_axis_xyz(axis, lanes), vu0_clear(), lanes);
}

/* The camera's axes turned about the first one, scaled, and put a little in front of a point. */
static __inline__ void face(const vu0_q *position, vu0_q *out, f32 size, f32 distance, f32 angle) {
    vu0_q quat = axis_quat(camera_basis[0], angle);
    vu0_q x, y, z;
    s32 acc;

    x = vu0_spin_acc(camera_basis[0], vu0_scale(quat, vu0_root2_x()), acc);
    y = vu0_spin_acc(camera_basis[1], vu0_scale(quat, vu0_root2_x()), acc);
    z = vu0_spin_acc(camera_basis[2], vu0_scale(quat, vu0_root2_x()), acc);
    y = vu0_scale_xyz(y, vu0_float_x(size));
    z = vu0_scale_xyz(z, vu0_float_x(size));
    {
        vu0_q in = x, front, r, product, ones, sum, scale;
        vu0_q saved[2];
        s32 bits, word, state;

        ones = vu0_ones();
        product = vu0_mul(in, in);
        word = vu0_word(distance);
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

/* A point turned and moved by a matrix. */
static __inline__ void put(vu0_q *points, s32 i, vu0_q v, const vu0_q *m) {
    vu0_q point[1];

    point[0] = vu0_turn4(v, m);
    points[i] = point[0];
}

/* Draws a square at a point, turned to the camera. */
static __inline__ void draw_square(const vu0_q *position, f32 size, f32 distance, f32 angle) {
    vu0_q m[4];
    s32 i;

    face(position, m, size, distance, angle * 0.5f);
    for (i = 0; i < 4; i++) {
        put(D_L00_00222350, i, unit_square_corners_pal[i], m);
    }
    draw_buffers_submit_quad_pal(&D_L00_00222350, 1);
}

/* Sets the colour of the square's four corners. */
static __inline__ void set_color(u32 color) {
    D_L00_00222354[0] = color;
    D_L00_00222354[1] = color;
    D_L00_00222354[2] = color;
    D_L00_00222354[3] = color;
}

/* FAKEMATCH: the disc saves $s0, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void squad_bot_hit_glows_draw(Moby *moby) __attribute__((register_precision(s0, 128)));

/* Draws two glows that turn against each other in front of an object; they grow while its counter is below 10. */
void squad_bot_hit_glows_draw(Moby *moby) {
    f32 size = 0.2f;
    vu0_q position = squad_bot_get_muzzle_position(moby, 0);

    if (moby->count < 8) {
        size = (f32)moby->count / 8.666667f * 0.2f;
    }
    gs_set_texture_pal(&D_L00_00222350, 0x59);
    gs_set_blend_mode(&D_L00_00222350, 0, 1, 1);
    copy_aligned(D_L00_00222358, entry(strip_texcoord_sets_pal, 3), 0x20);
    set_color(0x80800000);
    draw_square(&position, size, -0.1f, (f32)(game_frame_count % 60) * 3.14159274f / 30.0f - 3.14159274f);
    set_color(0x80806060);
    draw_square(&position, size * 0.9f, -0.15f, -((f32)(game_frame_count % 70) * 3.14159274f / 35.0f) - 3.14159274f);
}
