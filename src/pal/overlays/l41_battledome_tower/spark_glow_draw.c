/* cflags: -G16 @divpad -mvu0-use-vf0-vf12 */
/* PAL counterpart of func_L41_003BCD00. */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

/* A skeleton: the rows of its turn and its kind. */
typedef struct {
    u8 pad0[0xBC];
    s16 kind;
    u8 padBE[2];
    vu0_q turn[3];
} Frame;

/* The object's variables. */
typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Vars;

/* The quaternion of a turn around a unit axis, from half the angle. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 half) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(half, vf15);

    return vu0_sub_y_w(vu0_axis_xyz(axis, lanes), vu0_clear_here(), lanes);
}

/* An object. */
typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad1C[4];
    u8 state;
    u8 pad21[0x49];
    u16 count;
    u8 pad6C[0x40];
    Vars *vars;
    u8 padB0[8];
    Frame *frame;
} Moby;

/* A quad for the drawing code. */
typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[4][2];
    u8 pad70[8];
    u64 texture;
    u64 pad80;
    u64 alpha;
} Quad;

s32 spark_glow_bend_texture = 0x15;
extern vu0_q spark_glow_first_points[];
extern vu0_q spark_glow_second_points[];
vu0_q *spark_glow_bend_points_ptr = spark_glow_first_points;
vu0_q *spark_glow_bend_points_class_1f5_ptr = spark_glow_second_points;
f32 D_00220CA4 = 2.0f;
extern s16 spark_glow_quad_indices[4][4];
extern vu0_q camera_eye_position_l41[];
extern u64 texture_cache_get_tex0(s32, s32);
extern void gfx_draw_textured_quad(void *, Quad *, s32, s32);
extern void gs_set_register_cached_pal(void *, s32, u64, s32);
extern f32 fast_fmod(f32, f32);
extern s32 lerp_int(s32, s32, f32);

/* The square being drawn: its corners, their colours and its texture. */
typedef struct {
    vu0_q *corners;
    u32 *colors;
    s32 tex;
} Square;

extern Square quad_corners_l41;
extern s32 game_frame_count;
extern vu0_q spark_glow_axes[];
extern u8 quad_texcoord_sets_l41[];
extern vu0_q spark_glow_quad_corners[];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void draw_buffers_submit_quad_pal(void *, s32);
extern void copy_aligned(s32, void *, s32);

/* An entry of a table of 0x20 byte entries. */
static __inline__ u8 *entry(u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Writes a point, turned and moved by a matrix, into a list. */
static __inline__ void put(vu0_q *points, s32 i, vu0_q v, const vu0_q *m) {
    vu0_q point[1];

    point[0] = vu0_turn4(v, m);
    points[i] = point[0];
}

/* A point turned and moved by a matrix. */
static __inline__ vu0_q placed(vu0_q v, const vu0_q *m) {
    vu0_q point[1];

    point[0] = vu0_turn4(v, m);
    return point[0];
}

/* Copies a vector. */
static __inline__ void set(vu0_q *o, const vu0_q *v) {
    *o = *v;
}

/* Gives a vector another height. */
static __inline__ void raise(vu0_q *v, const f32 *y) {
    *v = vu0_set_y(*v, vu0_float_x(*y));
}

/* Makes the quaternion of a turn around an axis in memory. */
static __inline__ void set_quat(vu0_q *quat, const vu0_q *axis, f32 half) {
    *quat = axis_quat(*axis, half);
}

/* Makes a vector longer. */
static __inline__ void grow(vu0_q *v, f32 scale) {
    *v = vu0_scale_xyz(*v, vu0_float_x(scale));
}

/* The camera's axes turned about the first one, scaled, and put a little in front of a point. */
static __inline__ void face(const vu0_q *position, vu0_q *out, f32 size, f32 distance, f32 angle) {
    vu0_q quat;
    vu0_q x, y, z;
    s32 acc;

    set_quat(&quat, &spark_glow_axes[0], angle);
    x = vu0_spin_acc(spark_glow_axes[0], vu0_scale(quat, vu0_root2_x()), acc);
    y = vu0_spin_acc(spark_glow_axes[1], vu0_scale(quat, vu0_root2_x()), acc);
    z = vu0_spin_acc(spark_glow_axes[2], vu0_scale(quat, vu0_root2_x()), acc);
    grow(&y, size);
    grow(&z, size);
    {
        vu0_q in = x, front, r, product, ones, sum, scale;
        vu0_q saved[2];
        s32 bits, word, state;

        ones = vu0_ones();
        product = vu0_mul(in, in);
        word = vu0_word(-distance);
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

/* Draws a square at a point, turned to the camera. */
static __inline__ void draw_square(const vu0_q *position, f32 size, f32 distance, f32 angle) {
    vu0_q m[4];
    s32 i;

    face(position, m, size, distance, angle * 0.5f);
    for (i = 0; i < 4; i++) {
        put(quad_corners_l41.corners, i, spark_glow_quad_corners[i], m);
    }
    draw_buffers_submit_quad_pal(&quad_corners_l41, 1);
}

/* Sets the colour of the square's four corners. */
static __inline__ void set_color(u32 color) {
    quad_corners_l41.colors[0] = color;
    quad_corners_l41.colors[1] = color;
    quad_corners_l41.colors[2] = color;
    quad_corners_l41.colors[3] = color;
}

/* The turn of a frame as a matrix with nothing in its last row but the 1. */
static __inline__ void set_matrix(vu0_q *m, const vu0_q *turn) {
    m[0] = turn[0];
    m[1] = turn[1];
    m[2] = turn[2];
    vu0_store_unit(&m[3]);
}

/* FAKEMATCH: the disc saves $s0, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void spark_glow_draw(Moby *moby) __attribute__((register_precision(s0, 128)));

/* Draws the object's two glows, which turn against each other, and in state 1 the four quads that bend the picture behind it. The
 * do { } while (0) keeps the colour, the height and the frame's kind in one block, as the disc has them. */
void spark_glow_draw(Moby *moby) {
    Vars *vars = moby->vars;

    if (vars == 0) {
        return;
    }
    if (moby->state != 3 || moby->count < 8) {
        s32 alpha = 0x40;
        f32 size;
        u32 color;

        if (moby->state == 3) {
            alpha = lerp_int(0x40, 0, (f32)moby->count / 8.666667f);
        }
        color = (alpha << 24) | 0x404080;
        size = 0.4f;
        if (moby->state == 3) {
            size += (f32)moby->count / 17.0f;
        }
        gs_set_texture_pal(&quad_corners_l41, 0x59);
        gs_set_blend_mode(&quad_corners_l41, 0, 1, 1);
        set_color(color);
        copy_aligned(quad_corners_l41.tex, entry(quad_texcoord_sets_l41, 3), 0x20);
        draw_square(&vars->position, size, 0.0f, (f32)(game_frame_count % 60) * 3.14159274f / 30.0f - 3.14159274f);
        copy_aligned(quad_corners_l41.tex, entry(quad_texcoord_sets_l41, 0), 0x20);
        draw_square(&vars->position, size, 0.0f, -((f32)(game_frame_count % 70) * 3.14159274f / 35.0f) - 3.14159274f);
    }
    if (moby->state == 1) {
        Quad quad;
        vu0_q m[4];
        const vu0_q *points;
        s32 i, j, n;
        f32 z;
        s32 kind;
        const Frame *frame;
        register u32 color __asm__("$3"); /* FAKEMATCH: a pin; the disc leaves the free $v0 out, which local-alloc does only beside a value that still lives in it: no plain form keeps the texture that long. */
        register u64 alpha __asm__("$4"); /* FAKEMATCH: a pin, for the same reason as color. */

        for (n = 3; n != -1; n--) {
        }
        quad.texture = texture_cache_get_tex0(spark_glow_bend_texture, 1);
        alpha = 0x8000000044UL;
        quad.alpha = alpha;
        do {
            color = 0x107F7F7F;
            quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = color;
            z = moby->z;
            kind = 0x1F5;
        } while (0);
        frame = moby->frame;
        set_matrix(m, frame->turn);
        ((f32 *)&m[3])[2] = z;
        points = frame->kind == kind ? spark_glow_bend_points_class_1f5_ptr : spark_glow_bend_points_ptr;
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 4; i++) {
                vu0_q away;

                {
                    vu0_q corner = placed(points[spark_glow_quad_indices[j][i]], m), eye;

                    set(&quad.v[i], &corner);
                    eye = camera_eye_position_l41[0];
                    away = vu0_sub_xyz(corner, eye);
                }
                {
                    f32 y = vec_z(away);

                    raise(&away, &y);
                }
                away = vu0_resize_xy(&away, D_00220CA4);
                quad.uv[i][0] = vec_x(away) * 0.5f + 0.5f;
                quad.uv[i][0] = fast_fmod(quad.uv[i][0], 8.0f);
                quad.uv[i][1] = vec_y(away) * 0.5f + 0.5f;
                quad.uv[i][1] = fast_fmod(quad.uv[i][1], 8.0f);
            }
            gfx_draw_textured_quad(&quad_corners_l41, &quad, 0, 0);
        }
        gs_set_register_cached_pal(&quad_corners_l41, 0x47, 0x5360B, 0);
    }
}
