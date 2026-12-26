/* cflags: @divpad -G16 -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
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

extern DrawContext D_00221270;
extern View camera_position[];
extern Axes view_billboard_axes[];
extern s32 current_view;
extern s32 billboard_blend_modes[];
extern u8 billboard_texture_coords[];
extern vu0_q billboard_corner_offsets[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);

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

    view = vu0_sub_xyz(camera_position[0].position, *at);
    vu0_normalize(&view);
    side = cross(view, view_billboard_axes[current_view].rows[0], view, &acc);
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
    for (i = 0; i < 4; i++) {
        put_at(&D_00221270.verts[i], &billboard_corner_offsets[i], m);
    }
}

/* Makes the matrix of a sprite that faces the camera: axes and centre. eye is the line of sight, then the centre. */
static __inline__ void place(const vu0_q *at, f32 size, f32 depth, vu0_q *m) {
    vu0_q eye, row, view, side, up, right, high, base;
    s32 acc;

    eye = vu0_sub_xyz(camera_position[0].position, *at);
    row = view_billboard_axes[current_view].rows[0];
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

/* Draws a sprite that faces the camera, moved towards it by a depth and turned by an angle. */
void draw_billboard(const vu0_q *position, s32 texture, u32 color, s32 blend_index, f32 size, f32 depth, f32 rotation) {
    gs_set_texture(&D_00221270, texture);
    gs_set_blend_mode(&D_00221270, billboard_blend_modes[blend_index], 1, 1);
    D_00221270.colors[0] = color;
    D_00221270.colors[1] = color;
    D_00221270.colors[2] = color;
    D_00221270.colors[3] = color;
    copy_aligned(D_00221270.texcoords, entry(billboard_texture_coords, 3), 0x20);
    if (rotation != 0.0f) {
        place_turned(position, size, depth, rotation);
    } else {
        vu0_q m[4];
        s32 i;

        place(position, size, depth, m);
    for (i = 0; i < 4; i++) {
        put_at(&D_00221270.verts[i], &billboard_corner_offsets[i], m);
    }
    }
    draw_buffers_submit_quad(&D_00221270, 1);
}
