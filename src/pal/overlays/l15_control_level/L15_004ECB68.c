/* cflags: @divpad -mvu0-use-vf0-vf11 -fno-rerun-loop-opt */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q end;
    vu0_q points[3];
    vu0_q speeds;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
} Moby;

/* The colours and the texture corners of the quad that is drawn. */
typedef struct {
    s32 *colors;
    void *texcoords;
} Tables;

/* A camera: its position, then its axes. */
typedef struct {
    vu0_q rows[1];
    u8 pad10[0x470 - 0x10];
} View;

extern s32 current_view;
extern s32 D_002203B8;
extern vu0_q *quad_corners;
extern Tables quad_colors_full;
extern s32 D_002225A0;
extern vu0_q camera_eye_position;
extern View D_0022D050[];
extern vu0_q billboard_corner_offsets[];
extern u8 billboard_texture_coords[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void draw_buffers_submit_quad_pal(void *, s32);
extern void ribbon_moby_request_spawn(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern f32 angle_add_pal(f32, f32);
extern f32 rand_range_pal(f32, f32);

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* Puts corner i of a sprite, turned and moved by m; nothing without a matrix. */
static __inline__ void put_corner(s32 i, const vu0_q *m) {
    vu0_q r[1];

    /* FAKEMATCH: the matrix is always there and cse deletes the test; it ends cse's block in front of the row loads, which
     * otherwise become sp+N while the disc reads the rows through a copy of the pointer. */
    if (!m) {
        return;
    }
    r[0] = vu0_turn4(billboard_corner_offsets[i], m);
    quad_corners[i] = r[0];
}

/* The axes of a sprite that faces the camera, turned about the line of sight. */
static __inline__ void draw(const vu0_q *at, f32 size, f32 depth, f32 angle) {
    vu0_q m[4];
    vu0_q view, side, up, quat, right, top;
    s32 i, acc;

    view = vu0_sub_xyz(camera_eye_position, *at);
    vu0_normalize_slot(&view);
    quat = vu0_axis_quat(view, angle * 0.5f);
    side = vu0_cross_acc(view, D_0022D050[current_view].rows[0], view, acc);
    up = vu0_cross_acc(side, view, side, acc);
    view = vu0_spin_on_acc(view, vu0_scale_root2_apart(quat), acc);
    side = vu0_spin_on_acc(side, vu0_scale_root2_apart(quat), acc);
    up = vu0_spin_acc(up, vu0_scale_root2_apart(quat), acc);
    side = vu0_resize_at_acc(&side, size, &acc);
    right = side;
    side = vu0_resize_at_acc(&up, size, &acc);
    top = side;
    up = vu0_resize_copy(view, depth);
    side = vu0_set_w_one(vu0_add_xyz(up, *at));
    set_rows(m, view, right, top, side);
    for (i = 0; i < 4; i++) {
        put_corner(i, m);
    }
    draw_buffers_submit_quad_pal(&quad_corners, 1);
}

/* The four corners' colour. */
static __inline__ void set_colors(s32 color) {
    quad_colors_full.colors[0] = color;
    quad_colors_full.colors[1] = color;
    quad_colors_full.colors[2] = color;
    quad_colors_full.colors[3] = color;
}

/* FAKEMATCH: the disc saves $s4 and $s5, which hold the word of the root of 2, with sq. The word is a 32-bit variable and GCC saves
 * with sq only a register that an insn sets in a 128-bit mode: no C form gives both.
 * The compiler drops the first attribute of a list, so $s4 is named twice. */
void func_L15_004ECB68(Moby *moby)
    __attribute__((register_precision(s4, 128)))
    __attribute__((register_precision(s4, 128)))
    __attribute__((register_precision(s5, 128)));

/* Sets w of the vector at v. */
static __inline__ void set_w_at(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

/* Lane i of the vector at v. */
static __inline__ f32 lane_at(const vu0_q *v, s32 i) {
    return vu0_lane_by(*v, i);
}

/* Draws the turning sprites of an object: two on each of its three points and two on its own position. */
void func_L15_004ECB68(Moby *moby) {
    Vars *vars = moby->vars;
    f32 angles[4];
    f32 size, angle, angle2;

    if (moby->state == 1) {
        set_colors(0xFF20F040);
        ribbon_moby_request_spawn(&D_002225A0, &moby->position, &vars->end, 4, 4, 1, 0, 0, 0, 0x80008000);
    }
    gs_set_texture_pal(&quad_corners, 0x43);
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    D_002203B8 |= 1;
    copy_aligned(quad_colors_full.texcoords, entry(billboard_texture_coords, 3), 0x20);
    {
    s32 i;
    for (i = 0; i < 3; i++) {
        f32 part;

        /* FAKEMATCH: an empty barrier without code. global-alloc ties the addresses of view and angles (5 references, lives 407 and
         * 408); one insn more in the loop gives view the first register, as on the disc. */
        __asm__("");
        angles[i] = lane_at(&vars->points[i], 3);
        part = (2.0f - i) * 0.5f;
        angles[i] = angle_add_pal(angles[i], vu0_lane_by(vars->speeds, i + 1) * 0.017453292f * 0.020000001f);
        set_colors(((s32)((part * 0.75f + 0.1f) * 255.0f) << 24) | 0x20F040);
        size = rand_range_pal(0.5f, 0.6f);
        draw(&vars->points[i], size, size * 0.5f, lane_at(&vars->points[i], 3));
        set_colors(((s32)((part * 0.75f + 0.1f) * 127.0f) << 24) | 0x108020);
        size *= rand_range_pal(0.7f, 0.8f);
        draw(&vars->points[i], size, size * 0.5f, lane_at(&vars->points[i], 3));
        set_w_at(&vars->points[i], vu0_load_w(angles[i]));
    }
    }
    angle = vu0_lane_by(vars->end, 3);
    angle = angle_add_pal(angle, vu0_lane_by(vars->speeds, 0) * 0.017453292f * 0.020000001f);
    set_colors(0xFF20F040);
    size = rand_range_pal(0.5f, 0.6f);
    draw(&moby->position, size, size * 0.5f, vu0_lane_by(vars->end, 3));
    set_colors(0x7F108020);
    size *= rand_range_pal(0.7f, 0.8f);
    angle2 = vu0_lane_by(vars->end, 3);
    draw(&moby->position, size, size * 0.5f, angle2);
    vars->end = vu0_set_w(vars->end, vu0_w_float(angle));
}
