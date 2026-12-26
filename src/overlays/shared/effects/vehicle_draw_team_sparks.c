/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x30C];
    s32 team;
} Owner;

typedef struct {
    u8 pad00[0x170];
    Owner *owner;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    s32 color;
    u8 pad4[0xC];
} Team;

typedef struct {
    s32 *colors;
    void *coords;
} Sheet;

typedef struct {
    vu0_q position;
    u8 pad10[0x470 - 0x10];
} View;

typedef struct {
    vu0_q rows[4];
    u8 pad40[0x470 - 0x40];
} Axes;

extern vu0_q vehicle_team_spark_offset;
vu0_q *vehicle_team_spark_offset_ptr = &vehicle_team_spark_offset;
extern vu0_q *quad_corners;
extern Sheet quad_colors;
extern s32 current_view;
extern View camera_eye_position[];
extern Axes camera_view_axes[];
extern vu0_q billboard_corner_offsets[4];
extern u8 quad_uv_table[];
extern Team team_colors[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit_quad(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern s32 color_mix(s32, s32, f32);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern f32 rand_angle(void);

static __inline__ const vu0_q *eye_row(s32 i) {
    s32 at = i * 0x470;
    return (const vu0_q *)((const u8 *)camera_view_axes + at);
}
/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Cross product of a and b with the caller's ACC variable; w comes from old. */
static __inline__ vu0_q cross(vu0_q old, vu0_q a, vu0_q b, s32 *acc) {
    old = vu0_cross_acc(old, a, b, *acc);
    return old;
}

/* v turned by a unit quaternion. */
static __inline__ vu0_q turn(vu0_q v, vu0_q quat, s32 *acc) {
    return vu0_spin_acc(v, vu0_scale_root2_apart(quat), *acc);
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* The place of one of the object's parts. */
static __inline__ void part_place(vu0_q *out, Moby *moby, s32 part) {
    vu0_q m[4];
    vu0_q r[1];

    moby_joint_world_matrix(moby, part, m);
    r[0] = vu0_turn4(*vehicle_team_spark_offset_ptr, m);
    *out = r[0];
}

/* Stores a corner turned by a matrix. */
static __inline__ void put_corner(vu0_q *to, vu0_q v, const vu0_q *m, s32 *acc) {
    vu0_q out[1];

    /* FAKEMATCH: the matrix is always there and cse deletes the test; it ends cse's block in front of the row loads, which
     * otherwise become sp+N while the disc reads rows 1 to 3 through a copy of the pointer. */
    if (!m) {
        return;
    }
    out[0] = vu0_turn4_row(v, m[0], m[1], m[2], m[3], *acc);
    *to = out[0];
}

/* Puts the four corners of a sprite, turned about the line of sight. */
static __inline__ void place_turned(const vu0_q *at, f32 size, f32 depth, f32 angle) {
    vu0_q m[4];
    vu0_q view, side, up, quat, right;
    s32 i, acc;

    view = vu0_sub_xyz(camera_eye_position[0].position, *at);
    vu0_normalize(&view);
    quat = vu0_axis_quat(view, angle * 0.5f);
    side = cross(view, *eye_row(current_view), view, &acc);
    up = cross(side, view, side, &acc);
    view = turn(view, quat, &acc);
    side = turn(side, quat, &acc);
    up = turn(up, quat, &acc);
    side = vu0_resize_at_acc(&side, size, &acc);
    right = side;
    side = vu0_resize_at_acc(&up, size, &acc);
    up = side;
    side = vu0_resize_at_acc(&view, depth, &acc);
    side = vu0_set_w_one(vu0_add_xyz(side, *at));
    set_rows(m, view, right, up, side);
    for (i = 0; i < 4; i++) {
        put_corner(&quad_corners[i], billboard_corner_offsets[i], m, &acc);
    }
}

/* FAKEMATCH: the disc saves $s2, $s3 and $s6, which hold the word of the root of 2, with sq. The word is a 32-bit variable and GCC
 * saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both.
 * The compiler drops the first attribute of a list, so $s2 is named twice. */
void vehicle_draw_team_sparks(Moby *moby)
    __attribute__((register_precision(s2, 128)))
    __attribute__((register_precision(s2, 128)))
    __attribute__((register_precision(s3, 128)))
    __attribute__((register_precision(s6, 128)));

/* Draws a spark in the owner's colour at six of the object's parts, each turned by a random angle. */
void vehicle_draw_team_sparks(Moby *moby) {
    if (moby->vars != 0) {
        s32 color = color_mix(team_colors[moby->vars->owner->team].color | 0x80000000, 0x80808080, 0.1f);
        s32 i;

        gs_set_blend_mode(&quad_corners, 0, 1, 1);
        gs_set_texture(&quad_corners, 11);
        quad_colors.colors[0] = color;
        quad_colors.colors[1] = color;
        quad_colors.colors[2] = color;
        quad_colors.colors[3] = color;
        copy_aligned(quad_colors.coords, entry(quad_uv_table, 3), 0x20);
        for (i = 0; i < 6; i++) {
            vu0_q place;

            part_place(&place, moby, i + 9);
            place_turned(&place, 0.3f, 0.2f, rand_angle());
            draw_buffers_submit_quad(&quad_corners, 1);
        }
    }
}
