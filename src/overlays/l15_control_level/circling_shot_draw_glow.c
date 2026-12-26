/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
} Moby;

typedef struct {
    vu0_q rows[3];
    u8 pad30[0x470 - 0x30];
} Axes;

extern vu0_q *quad_corners;
extern struct {
    s32 *colors;
    void *texcoords;
} quad_colors;
extern vu0_q camera_eye_position;
extern Axes D_0022CF50[];
extern s32 current_view;
extern u8 billboard_texture_coords[];
extern vu0_q billboard_corner_offsets[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

static __inline__ void set_colors(s32 color) {
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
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

    view = vu0_sub_xyz(camera_eye_position, *at);
    vu0_normalize(&view);
    quat = vu0_axis_quat(view, angle * 0.5f);
    side = cross(view, D_0022CF50[current_view].rows[0], view, &acc);
    up = cross(side, view, side, &acc);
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
        put_at(&quad_corners[i], &billboard_corner_offsets[i], m);
    }
}

/* FAKEMATCH: the disc saves $s0, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void circling_shot_draw_glow(Moby *moby) __attribute__((register_precision(s0, 128)));

/* Draws the glow of a moby as two sprites that face the camera, each turned and sized at random. */
void circling_shot_draw_glow(Moby *moby) {
    f32 size, angle, spin;

    gs_set_texture(&quad_corners, 0x31);
    gs_set_blend_mode(&quad_corners, 0, 1, 1);
    copy_aligned(quad_colors.texcoords, entry(billboard_texture_coords, 3), 0x20);
    if (moby->state == 0) {
        size = rand_range(0.75f, 1.25f) * 0.25f;
        set_colors(0x8000A0C0);
        angle = rand_angle();
        place_turned(&moby->position, size, size * 0.5f, angle);
        draw_buffers_submit_quad(&quad_corners, 1);
        size = rand_range(0.75f, 1.25f);
        set_colors(0x4010C0C0);
        angle = rand_angle();
        place_turned(&moby->position, size, size * 0.5f, angle);
        draw_buffers_submit_quad(&quad_corners, 1);
    } else {
        size = rand_range(0.75f, 1.25f) * 0.5f;
        set_colors(0x801040FF);
        spin = rand_angle();
        place_turned(&moby->position, size, size * 0.5f, spin);
        draw_buffers_submit_quad(&quad_corners, 1);
        size = rand_range(0.75f, 1.25f) * 1.5f;
        set_colors(0x400010FF);
        angle = rand_angle();
        place_turned(&moby->position, size, size * 0.5f, angle);
        draw_buffers_submit_quad(&quad_corners, 1);
    }
}
