/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x5F0];
    void *weapon_moby;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

extern void moby_joint_world_matrix(void *, s32, vu0_q *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    void *texcoords;
} quad_colors;
extern u8 strip_texcoord_sets[];
extern vu0_q unit_square_corners[];
extern vu0_q camera_position;
extern vu0_q camera_basis[];
extern vu0_q collision_hit_point;

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Draws a strip along a line that faces the camera, with the texture and colors of the context. */
static __inline__ void draw_in(const vu0_q *from, const vu0_q *to, f32 width, vu0_q *saved) {
    f32 height = 0.0f;
    vu0_q eye, along;
    vu0_q t, lift, side, near_side, far_side;

    eye = vu0_sub_xyz(camera_position, *from);
    along = vu0_sub_xyz(*to, *from);
    t = vu0_cross_xyz(along, eye, along);
    t = vu0_resize_in(t, width, saved);
    side = t;
    set_vec(&t, &eye);
    lift = vu0_resize_copy_in(t, -height, saved);
    t = side;
    t = vu0_add_xyz(t, lift);
    near_side = t;
    far_side = vu0_sub_xyz(lift, side);
    quad_corners[0] = vu0_add_xyz(*from, near_side);
    quad_corners[1] = vu0_add_xyz(*from, far_side);
    quad_corners[2] = vu0_add_xyz(*to, near_side);
    quad_corners[3] = vu0_add_xyz(*to, far_side);
    draw_buffers_submit_quad(&quad_corners, 1);
}

/* The four rows of a matrix: three axes and a place, which becomes a point (w = 1). */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q place) {
    place = vu0_set_w(place, vu0_w_const(0x3F80));
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = place;
}

/* Corner i of the square. */
static __inline__ vu0_q corner(s32 i) {
    return unit_square_corners[i];
}

/* A corner turned by the four rows of a square. */
static __inline__ void put(vu0_q *out, vu0_q v, vu0_q first, const vu0_q *rows) {
    vu0_q turned[1];
    s32 acc;

    turned[0] = vu0_turn4_row(v, first, rows[1], rows[2], rows[3], acc);
    *out = turned[0];
}

/* Draws a small square at a point, turned to the camera. */
static __inline__ void draw_square(const vu0_q *at, vu0_q size, f32 depth) {
    vu0_q x = camera_basis[0];
    vu0_q y = camera_basis[1];
    vu0_q z = camera_basis[2];
    vu0_q base;
    vu0_q m[4];
    vu0_q *rows;
    s32 i;

    y = vu0_scale_xyz(y, size);
    z = vu0_scale_xyz(z, size);
    rows = m;
    base = vu0_resize_at(&x, -depth);
    base = vu0_add_xyz(base, *at);
    set_rows(rows, x, y, z, base);
    for (i = 0; i < 4; i++) {
        const vu0_q *row = m;

        put(&quad_corners[i], corner(i), row[0], row);
    }
    draw_buffers_submit_quad(&quad_corners, 1);
}

/* Turns and moves a point by a matrix. */
static __inline__ void turn(vu0_q *v, const vu0_q *m) {
    *v = vu0_turn4_self(*v, m);
}

static __inline__ void move(vu0_q *out, const vu0_q *a, const vu0_q *way, vu0_q k) {
    *out = vu0_add_xyz(*a, vu0_scale_xyz(*way, k));
}

/* Draws the aiming line of the weapon from bone 2 up to the first thing it hits, with a spot of
   light at the hit. */
void turret_draw_aim_line(Moby *moby) {
    vu0_q frame[4];
    vu0_q from;
    vu0_q to;
    Vars *vars;
    vu0_q saved[2];
    s32 hit;

    if (moby == 0 || (vars = moby->vars) == 0) {
        return;
    }
    hit = 0;
    moby_joint_world_matrix(vars->weapon_moby, 2, frame);
    from = join(vu0_pair_const_q(0x3E3851EC, 0x3DCCCCCD), vu0_pair_const_q(0, 0x3F800000));
    turn(&from, frame);
    move(&to, &from, &frame[1], vu0_const_x(0xC2800000));
    if (coll_test_line(&from, &to, 0, vars->weapon_moby, 0)) {
        hit = 1;
        to = collision_hit_point;
    }
    gs_set_texture(&quad_corners, 0x16);
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    quad_colors.colors[0] = 0x800000FF;
    quad_colors.colors[1] = 0x800000FF;
    quad_colors.colors[2] = 0xFF;
    quad_colors.colors[3] = 0xFF;
    copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
    draw_in(&from, &to, 0.03f, saved);
    if (hit) {
        gs_set_texture(&quad_corners, 0x31);
        gs_set_blend_mode(&quad_corners, 0, 1, 1);
        quad_colors.colors[0] = 0x80101080;
        quad_colors.colors[1] = 0x80101080;
        quad_colors.colors[2] = 0x80101080;
        quad_colors.colors[3] = 0x80101080;
        copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
        draw_square(&to, vu0_const_x(0x3E19999A), 0.0f);
    }
}
