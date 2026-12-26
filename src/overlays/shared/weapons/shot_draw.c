/* cflags: @divpad -G16 -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q *verts;
    u32 *colors;
    void *texcoords;
} DrawContext;

typedef struct {
    vu0_q position;
    u8 pad10[0x290 - 0x10];
    vu0_q rows[4];
    u8 pad2D0[0x470 - 0x2D0];
} View;

typedef struct {
    vu0_q rows[4];
    u8 pad40[0x470 - 0x40];
} Axes;

typedef struct {
    u8 pad0[0x30];
    f32 length;
    u8 pad34[0x4A - 0x34];
    u8 landed;
    u8 pad4B[0x54 - 0x4B];
    s32 color_index;
} Shot;

typedef struct {
    u8 pad0[0xC];
    s32 sprite_color;
    u8 pad10[8];
    f32 sprite_size;
    u8 pad1C[8];
    f32 sprite_lead;
    u8 sprite_spins;
    u8 pad29[0x38 - 0x29];
    s32 sprite_texture;
    u8 pad3C[8];
    s32 sprite_texcoord_set;
    u8 pad48[8];
    s32 sprite_blend_mode;
} ShotKind;

typedef struct {
    s32 color;
    u8 pad4[12];
} Tint;

extern DrawContext quad_corners;
extern View camera_position[];
extern Axes D_00230450[];
extern s32 current_view;
extern u8 strip_texcoord_sets[];
extern Tint shot_colors[];
extern vu0_q unit_square_corners[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern s32 color_mix(s32, s32, f32);
extern f32 rand_angle(void);

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* v with w = 1. */
static __inline__ vu0_q set_w1(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* Cross product of a and b with the caller's ACC variable; w comes from old. */
static __inline__ vu0_q cross(vu0_q old, vu0_q a, vu0_q b, s32 *acc) {
    old = vu0_cross_acc(old, a, b, *acc);
    return old;
}

/* v turned by a unit quaternion. */
static __inline__ vu0_q turn(vu0_q v, vu0_q quat, s32 *acc) {
    return vu0_spin_acc(v, vu0_scale(quat, vu0_root2_x()), *acc);
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* The point at v turned and moved by m. */
static __inline__ void put_at(vu0_q *out, const vu0_q *v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*v, m);
    *out = r[0];
}

/* Puts the four corners of a sprite, turned about the line of sight. */
static __inline__ void place_turned(const vu0_q *at, f32 size, f32 depth, f32 angle) {
    vu0_q m[4];
    vu0_q view, side, up, quat, right;
    s32 i, acc;
    const vu0_q *p;

    view = vu0_sub_xyz(camera_position[0].position, *at);
    vu0_normalize(&view);
    side = cross(view, D_00230450[current_view].rows[0], view, &acc);
    up = cross(side, view, side, &acc);
    quat = vu0_axis_quat(view, angle * 0.5f);
    view = turn(view, quat, &acc);
    side = turn(side, quat, &acc);
    up = turn(up, quat, &acc);
    side = vu0_resize_at_acc(&side, size, &acc);
    right = side;
    side = vu0_resize_at_acc(&up, size, &acc);
    up = side;
    side = vu0_resize_at_acc(&view, depth, &acc);
    side = set_w1(vu0_add_xyz(side, *at));
    set_rows(m, view, right, up, side);
    for (i = 0, p = m; i < 4; i++) {
        vu0_q out[1];

        out[0] = vu0_turn4_row(unit_square_corners[i], m[0], p[1], p[2], p[3], acc);
        quad_corners.verts[i] = out[0];
    }
}

/* Makes the matrix of a sprite that faces the camera: axes and centre. eye is the line of sight, then the centre. */
static __inline__ void place(const vu0_q *at, f32 size, f32 depth, vu0_q *m) {
    vu0_q eye, row, view, side, up, right, high, base;
    s32 acc;

    eye = vu0_sub_xyz(camera_position[0].position, *at);
    row = D_00230450[current_view].rows[0];
    view = eye;
    side = cross(view, row, view, &acc);
    up = cross(side, view, side, &acc);
    right = vu0_resize_at_acc(&side, size, &acc);
    high = vu0_resize_at_acc(&up, size, &acc);
    vu0_resize_into(base, eye, depth);
    eye = vu0_add_xyz(base, *at);
    base = eye;
    base = vu0_set_w(base, vu0_w_const(0x3F80));
    set_rows(m, view, right, high, base);
}

/* Length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Draws a shot as a sprite that faces the camera, a little ahead of its position along its velocity. */
void shot_draw(Shot *shot, ShotKind *kind, vu0_q position, vu0_q velocity) {
    vu0_q at;
    s32 color;

    at = vu0_add_xyz(position, vu0_scale_xyz(velocity, vu0_load_x(kind->sprite_lead)));
    gs_set_texture(&quad_corners, kind->sprite_texture);
    gs_set_blend_mode(&quad_corners, kind->sprite_blend_mode, 1, 1);
    copy_aligned(quad_corners.texcoords, entry(strip_texcoord_sets, kind->sprite_texcoord_set), 0x20);
    if (shot->color_index == -1) {
        color = kind->sprite_color;
    } else {
        color = shot_colors[shot->color_index].color | 0xFF000000;
    }
    if (shot->landed != 0) {
        u32 faded = color_mix(0, color, length_of(velocity) / shot->length);

        quad_corners.colors[0] = faded;
        quad_corners.colors[1] = faded;
        quad_corners.colors[2] = faded;
        quad_corners.colors[3] = faded;
    } else {
        quad_corners.colors[0] = color;
        quad_corners.colors[1] = color;
        quad_corners.colors[2] = color;
        quad_corners.colors[3] = color;
    }
    if (kind->sprite_spins != 0) {
        place_turned(&at, kind->sprite_size, 0.0f, rand_angle());
    } else {
        vu0_q m[4];
        s32 i;

        place(&at, kind->sprite_size, 0.0f, m);
        for (i = 0; i < 4; i++) {
            put_at(&quad_corners.verts[i], &unit_square_corners[i], m);
        }
    }
    draw_buffers_submit_quad(&quad_corners, 1);
}
