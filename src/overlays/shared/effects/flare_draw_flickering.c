/* cflags: @divpad -G16 -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q *corners;
    s32 *colors;
    void *image;
} Quad;

typedef struct {
    vu0_q up;
    u8 pad10[0x470 - 0x10];
} View;

typedef struct {
    vu0_q position;
    vu0_q target;
} Camera;

extern Quad quad_corners;
extern Camera camera_position;
extern View D_00230450[];
extern vu0_q unit_square_corners[];
extern u8 strip_texcoord_sets[];
extern s32 current_view;

extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void quad_draw_transformed(void *, vu0_q *, s32);

/* Entry i of a table of 0x20 byte entries. */
static __inline__ u8 *entry(u8 *table, s32 i) {
    return table + i * 0x20;
}

/* The quaternion of a turn around an axis. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 angle) {
    s32 vf15;
    vu0_q zero = vu0_clear();
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    return vu0_sub_y_w(vu0_scale_xyz(axis, lanes), zero, lanes);
}

/* The color word of four parts. */
static __inline__ s32 join_color(s32 alpha, s32 red, s32 green, s32 blue) {
    return (alpha << 24) | (red << 16) | ((green & 0xFF) << 8) | (blue & 0xFF);
}

/* Gives the four corners of the quad one color. */
static __inline__ void set_color(s32 color) {
    quad_corners.colors[0] = color;
    quad_corners.colors[1] = color;
    quad_corners.colors[2] = color;
    quad_corners.colors[3] = color;
}

/* Scales the second and third row of a matrix. */
static __inline__ void scale_rows(vu0_q *m, vu0_q scale) {
    m[1] = vu0_scale_xyz(m[1], scale);
    m[2] = vu0_scale_xyz(m[2], scale);
}

/* Gives a vector a length. The sum of its squares is known. */
static __inline__ vu0_q resize_by_sum(vu0_q v, vu0_q sum, f32 length) {
    vu0_q copy, out;
    vu0_q saved[2];
    s32 state;

    copy = v;
    saved[0] = sum;
    if (vu0_resize_test(length, sum, state)) {
        vu0_resize_product(out, copy, state);
    } else {
        out = vu0_clear_xyz(v);
    }
    return out;
}

/* Gives a row of a matrix a length. */
static __inline__ void resize_row(vu0_q *m, s32 row, f32 length) {
    m[row] = vu0_resize_copy(m[row], length);
}

/* Draws a flickering flare at a point: three quads of falling size that face the camera, turned by a random angle. */
void flare_draw_flickering(vu0_q *at, s32 color, s32 big) {
    vu0_q m[4];
    vu0_q view, side, up, quat, turned, place, sum, half, right;
    s32 blue, green, red, i, word, acc;
    f32 size;

    view = vu0_sub_xyz(camera_position.position, *at);
    vu0_normalize(&view);
    quat = view;
    quat = axis_quat(quat, rand_angle());
    {
        vu0_q ahead = view;

        right = vu0_cross_acc(ahead, D_00230450[current_view].up, ahead, acc);
    }
    turned = vu0_spin_acc(view, vu0_scale(quat, vu0_root2_x()), acc);
    view = turned;
    side = vu0_spin_acc(right, vu0_scale(quat, vu0_root2_x()), acc);
    up = vu0_cross_acc(side, turned, side, acc);
    place = view;
    sum = vu0_sum_acc(vu0_mul(place, place), vu0_ones(), acc);
    place = resize_by_sum(place, sum, 0.25f);
    place = vu0_add_xyz(place, *at);
    place = vu0_set_w(place, vu0_w_bits(0));
    m[0] = view;
    m[1] = side;
    m[2] = up;
    m[3] = place;
    red = color >> 17;
    green = color >> 9;
    blue = color >> 1;
    gs_set_texture(&quad_corners, 0x2C);
    gs_set_blend_mode(&quad_corners, 0, 1, 1);
    half = vu0_const_x(0x3F000000);
    copy_aligned(quad_corners.image, entry(strip_texcoord_sets, 3), 0x20);
    for (i = 0; i < 4; i++) {
        quad_corners.corners[i] = unit_square_corners[i];
    }
    word = join_color(rand_int(0x30, 0x40), red, green, blue);
    set_color(word);
    size = rand_range(0.6f, 0.8f);
    if (big != 0) {
        size += size;
    }
    resize_row(m, 1, size);
    resize_row(m, 2, size);
    quad_draw_transformed(&quad_corners, m, 1);
    scale_rows(m, half);
    word = color + (rand_int(0x40, 0x7F) << 24);
    set_color(word);
    quad_draw_transformed(&quad_corners, m, 1);
    scale_rows(m, half);
    word = (rand_int(0x40, 0x7F) << 24) + 0x7F7F7F;
    set_color(word);
    quad_draw_transformed(&quad_corners, m, 1);
}
