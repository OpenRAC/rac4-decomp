/* cflags: @divpad -G16 -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_11.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 *colors;
    void *texcoords;
} DrawContext;

typedef struct {
    vu0_q position;
    u8 pad10[0x460];
} View;

typedef struct {
    vu0_q rows[4];
    u8 pad40[0x470 - 0x40];
} Axes;

typedef struct {
    vu0_q target;
    vu0_q velocity;
    vu0_q f20;
    vu0_q basis[3];
    f32 f60;
    u8 pad64[0x1F0 - 0x64];
    u8 trail[0x50];
} MeteorVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    MeteorVars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    s32 f0;
    void (*f4)(vu0_q *, f32, s32, f32);
} Hook;

typedef struct {
    s32 f0[4];
    u32 color;
    s32 f14;
} TrailDef;

extern s32 game_frame_count;
extern vu0_q *quad_corners;
extern DrawContext quad_colors;
extern s32 D_002225A8__pal;
extern View D_0022CD00[];
extern Axes D_0022CF90[];
extern s32 current_view;
extern TrailDef meteor_trail_style;
extern vu0_q billboard_corner_offsets[];
extern u8 quad_texcoord_sets[];

extern Hook *class_vtable_get_pal(s32, s32, s32);
extern s32 color_mix_pal(s32, s32, f32);
extern void gs_set_texture_pal(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad_pal(void *, s32);
extern void tube_draw(s32 *, vu0_q *, s32, s32, s32, s32, f32);
extern s32 lerp_int(s32, s32, f32);
extern void trail_draw(void *, void *);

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

/* A rotation as the first three rows of a matrix. */
static __inline__ void copy_basis(vu0_q *m, const vu0_q *basis) {
    m[0] = basis[0];
    m[1] = basis[1];
    m[2] = basis[2];
    vu0_store_axis(&m[3]);
}

/* The unit vector of *v, in place. */
static __inline__ void unit(vu0_q *v, s32 *acc) {
    vu0_normalize_sum(v, vu0_sum_acc(vu0_mul(*v, *v), vu0_ones(), *acc));
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross(const vu0_q *a, const vu0_q *b, s32 *acc) {
    vu0_q r = *b;

    r = vu0_cross_acc(r, *a, r, *acc);
    return r;
}

/* Copies one vector. */
static __inline__ void copy(vu0_q *out, const vu0_q *in) {
    *out = *in;
}
/* Stores the unit vector of v. */
static __inline__ void unit_to(vu0_q *out, vu0_q v, s32 *acc) {
    *out = v;
    unit(out, acc);
}

/* The unit vector of v. */
static __inline__ vu0_q unit_of(vu0_q v, s32 *acc) {
    vu0_q r;
    unit_to(&r, v, acc);
    return r;
}

/* Makes the matrix of a sprite that faces the camera: offset leads from `at` to the camera, row is the camera's first axis. */
static __inline__ void place_at(vu0_q *m, const vu0_q *at, vu0_q offset, vu0_q row) {
    vu0_q eye = offset, view = eye, side, up, base, x, y;
    s32 acc;

    side = cross(&row, &view, &acc);
    up = cross(&view, &side, &acc);
    x = unit_of(side, &acc);
    y = unit_of(up, &acc);
    base = vu0_resize_at_acc(&eye, 0.0f, &acc);
    base = vu0_add_xyz(base, *at);
    base = vu0_set_w(base, vu0_w_const(0x3F80));
    set_rows(m, view, x, y, base);
}

/* Makes the matrix of a sprite of size 1 at a point. */
static __inline__ void place(const vu0_q *at, vu0_q *m) {
    place_at(m, at, vu0_sub_xyz(D_0022CD00[0].position, *at), D_0022CF90[current_view].rows[0]);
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

/* Draws a sprite of size 1 at a point. */
static __inline__ void draw(const vu0_q *at) {
    vu0_q m[4];
    s32 i, acc;

    place(at, m);
    for (i = 0; i < 4; i++) {
        put_corner(&quad_corners[i], billboard_corner_offsets[i], m, &acc);
    }
}

/* The point 0.95 behind another along the z axis of a rotation. */
static __inline__ vu0_q behind(const vu0_q *at, const vu0_q *basis) {
    return vu0_sub_xyz(*at, vu0_scale_xyz(basis[2], vu0_const_x(0x3F733333)));
}

/* Draws a falling meteor: its model, a glow that faces the camera, the flame behind it, and its trail. */
void meteor_draw(Moby *moby) {
    MeteorVars *vars = moby->vars;
    vu0_q m[4];

    if (moby->state == 1 || moby->state == 2 || moby->state == 4 || moby->state == 5) {
        Hook *hook = class_vtable_get_pal(0x2620, 0, 8);

        if (hook != 0) {
            copy_basis(m, moby->basis);
            if (moby->state == 4 || moby->state == 5) {
                copy(&m[3], &vars->f20);
            } else {
                copy(&m[3], &moby->position);
            }
            hook->f4(m, vars->f60, 3, moby->angle[2]);
        }
    }
    if (moby->state != 6) {
        f32 fade;
        s32 color;
        vu0_q **context;

        if (moby->state == 1) {
            fade = vars->f60;
        } else {
            fade = 1.0f;
            if (moby->state == 5) {
                fade = vars->f60;
            }
        }
        color = color_mix_pal(0, 0x80102080, fade);
        gs_set_texture_pal(&quad_corners, 0x3B);
        gs_set_blend_mode(&quad_corners, 2, 1, 1);
        quad_colors.colors[0] = color;
        quad_colors.colors[1] = color;
        quad_colors.colors[2] = color;
        quad_colors.colors[3] = color;
        copy_aligned(quad_colors.texcoords, entry(quad_texcoord_sets, 3), 0x20);
        context = &quad_corners;
        draw(&vars->target);
        draw_buffers_submit_quad_pal(context, 1);
        {
            f32 age = (game_frame_count % 25) / 25.0f;

            copy_basis(m, vars->basis);
            m[3] = behind(&vars->target, vars->basis);
            color = color_mix_pal(0, 0xFF103080, fade * fade);
            tube_draw(&D_002225A8__pal, m, 0x1F, color, 4, 0, age);
        }
    }
    if (moby->state != 1) {
        s32 alpha;

        meteor_trail_style.color &= 0xFFFFFF;
        if (moby->state == 1 || moby->state == 5) {
            alpha = lerp_int(0, 0xFF, vars->f60);
        } else {
            alpha = moby->state == 6 ? 0 : 0xFF;
        }
        meteor_trail_style.color |= alpha << 24;
        trail_draw(&D_002225A8__pal, vars->trail);
    }
}
