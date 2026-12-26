/* cflags: @divpad -mvu0-use-vf0-vf10 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;
typedef struct Link Link;

typedef struct {
    u8 pad0[0x244];
    Moby *first_follower;
    u8 pad248[0x1C];
    Link *links;
    u8 pad268[0x3C];
    Moby *next;
    u8 pad2A8[4];
    f32 size;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x11];
    s16 draw_dist;
    u8 pad34[0x78];
    Vars *vars;
};

/* A beam between two objects. */
struct Link {
    Moby *from;
    Moby *to;
    Link *next;
    f32 width;
    f32 phase;
};

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    vu0_q place;
    u8 pad10[0x1C0];
    vu0_q rows[4];
    u8 pad210[0x260];
} View;

typedef struct {
    vu0_q *points;
    s32 *colors;
} Strip;

extern s32 current_view;
extern Strip quad_corners;
extern struct {
    TexCoord *value;
} quad_uvs;
extern s32 draw_camera;
extern s32 flyer_link_count;
extern vu0_q camera_eye_position[];
extern View view_cameras[];
extern vu0_q billboard_corner_offsets[];
extern TexCoord quad_uv_table[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern void draw_buffers_submit_quad(void *, s32);
extern s32 effect_sphere_is_visible(void *, vu0_q *, f32, f32);
extern void copy_aligned(void *, const void *, u32);
extern s32 camera_test_segment_in_view(void *, vu0_q, vu0_q, f32, f32);

/* v with w = 1. */
static __inline__ vu0_q set_w1(vu0_q v) {
    return vu0_set_w(v, vu0_w_const(0x3F80));
}

/* Cross product of a and b with the caller's ACC variable; w comes from old. */
static __inline__ vu0_q cross(vu0_q old, vu0_q a, vu0_q b, s32 *acc) {
    old = vu0_cross_acc(old, a, b, *acc);
    return old;
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* The point at v turned and moved by m. */
static __inline__ void turn_to(vu0_q *out, const vu0_q *v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*v, m);
    *out = r[0];
}

static __inline__ void sub_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

static __inline__ void copy_to(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

static __inline__ vu0_q across(const vu0_q *end, const vu0_q *way, const vu0_q *eye) {
    vu0_q view = vu0_sub_xyz(*end, *eye);

    return vu0_cross_xyz(*way, view, *way);
}

/* Makes the matrix of a sprite that faces the camera: axes and centre. */
static __inline__ void place(const vu0_q *at, f32 width, f32 height, f32 depth, vu0_q *m) {
    vu0_q eye, row, view, side, up, right, high, base;
    s32 acc;

    sub_to(&side, camera_eye_position, at);
    copy_to(&eye, &side);
    copy_to(&row, &view_cameras[current_view].rows[0]);
    copy_to(&view, &side);
    side = cross(view, row, view, &acc);
    up = cross(side, view, side, &acc);
    right = vu0_resize_at_acc(&side, width, &acc);
    high = vu0_resize_at_acc(&up, height, &acc);
    base = vu0_resize_at_acc(&eye, depth, &acc);
    base = vu0_add_xyz(base, *at);
    base = set_w1(base);
    set_rows(m, view, right, high, base);
}

/* Puts the four corners of a sprite that faces the camera. */
static __inline__ void put_sprite(const vu0_q *at, f32 width, f32 height, f32 depth) {
    vu0_q m[4];
    s32 i;

    place(at, width, height, depth, m);
    for (i = 0; i < 4; i++) {
        turn_to(&quad_corners.points[i], &billboard_corner_offsets[i], m);
    }
}

/* Sets the place in the texture of a corner. */
static __inline__ void put_texcoord(s32 n, f32 u, f32 v) {
    quad_uvs.value[n].u = u;
    quad_uvs.value[n].v = v;
}

static __inline__ void put_color(s32 *out, const s32 *color) {
    *out = *color;
}

/* Gives the four corners one color. */
static __inline__ void put_colors(s32 color) {
    put_color(&quad_corners.colors[0], &color);
    put_color(&quad_corners.colors[1], &color);
    put_color(&quad_corners.colors[2], &color);
    put_color(&quad_corners.colors[3], &color);
}

/* Puts a corner width (negative for the other side) along across from a place. */
static __inline__ void put_at(vu0_q *out, const vu0_q *place, const vu0_q *across, const f32 *width) {
    vu0_q step = *across;

    step = vu0_scale_xyz(step, vu0_float_x(*width));
    *out = vu0_add_xyz(*place, step);
}

/* Puts the four corners of a beam, width to each side of its ends. */
static __inline__ void put_pair(s32 n, const vu0_q *place, const vu0_q *across, const f32 *width) {
    f32 other = -*width;

    put_at(&quad_corners.points[n], place, across, width);
    put_at(&quad_corners.points[n + 1], place, across, &other);
}

/* Puts a beam between two points, width to each side of the line. */
static __inline__ void put_beam(const vu0_q *from, const vu0_q *to, const vu0_q *near_side, const vu0_q *far_side, f32 width) {
    put_pair(0, from, near_side, &width);
    put_pair(2, to, far_side, &width);
}

/* Sets the texture coordinates of the strip to an entry of the table. */
static __inline__ void set_picture(const TexCoord *table, s32 index) {
    copy_aligned(quad_uvs.value, table + index * 4, 0x20);
}

/* In states 4 and 5, draws the pack's members as camera-facing sprites and each link as three
   layered beam strips. Stores the number of links. */
void flyer_draw_links(Moby *moby) {
    vu0_q eye;
    vu0_q near_side;
    vu0_q far_side;
    Vars *vars;
    Moby *member;
    Link *link;
    s32 link_count;

    if (moby == 0) {
        return;
    }
    if (moby->state == 0xFE) {
        return;
    }
    if (moby->state == 0xFD) {
        return;
    }
    vars = moby->vars;
    if (vars == 0) {
        return;
    }
    link_count = 0;
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    gs_set_texture(&quad_corners, 71);
    eye = view_cameras[0].place;
    member = vars->first_follower;
    if (moby->state == 4 || moby->state == 5) {
        while (member != 0) {
            Vars *own = member->vars;

            if (effect_sphere_is_visible(&draw_camera, &member->position, member->draw_dist, 2.0f) != -1) {
                put_sprite(&member->position, own->size * 2.0f, own->size * 2.0f, 0.0f);
                set_picture(quad_uv_table, 3);
                put_colors(0xFF102040);
                draw_buffers_submit_quad(&quad_corners, 1);
            }
            member = own->next;
        }
        link = vars->links;
        gs_set_texture(&quad_corners, 14);
        for (; link != 0; link = link->next) {
            vu0_q from = link->from->position;
            vu0_q to = link->to->position;

            if (camera_test_segment_in_view(&draw_camera, from, to, link->from->draw_dist, 1.5f) != -1) {
                vu0_q way, view;
                f32 width, phase, thin;

                sub_to(&way, &to, &from);
                sub_to(&view, &from, &eye);
                near_side = vu0_cross_xyz(way, view, way);
                vu0_normalize(&near_side);
                sub_to(&view, &to, &eye);
                far_side = vu0_cross_xyz(way, view, way);
                vu0_normalize(&far_side);
                width = link->width;
                phase = link->phase;
                put_beam(&from, &to, &near_side, &far_side, width * 1.5f);
                thin = width * 0.1f;
                put_texcoord(0, phase + -0.8f, 0);
                put_texcoord(1, phase + -0.8f, 1.0f);
                put_texcoord(2, phase + 0.8f, 0);
                put_texcoord(3, phase + 0.8f, 1.0f);
                put_colors(0x80203060);
                draw_buffers_submit(&quad_corners, 4, 1, 1);
                put_beam(&from, &to, &near_side, &far_side, thin);
                put_colors(0x30808080);
                draw_buffers_submit(&quad_corners, 4, 1, 1);
                put_beam(&from, &to, &near_side, &far_side, width * 1.5f);
                put_colors(0xDF000000);
                draw_buffers_submit(&quad_corners, 4, 1, 1);
            }
            link_count++;
        }
    }
    flyer_link_count = link_count;
}
