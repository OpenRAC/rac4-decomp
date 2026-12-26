/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[8];
    u64 regs[4];
} Quad;

typedef struct {
    u8 pad0[0x2CD0];
    vu0_q pos;
} Viewer;

typedef struct {
    u8 pad0[0x24];
    Viewer *viewer;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern u8 quad_corners[4];

extern u64 texture_cache_get_tex0(s32, s32);
extern void ribbon_points_extrapolate_end(vu0_q *, s32);
extern void quad_init_unit_square(Quad *);
extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);

/* v turned and moved by a matrix. */
static __inline__ void place(vu0_q *out, vu0_q v, const vu0_q *m, s32 *acc) {
    *out = vu0_turn4_acc(v, m, acc);
}

/* Turns and moves the vector v by a matrix. */
static __inline__ void move(vu0_q *v, const vu0_q *m, s32 *acc) {
    vu0_q r[1];

    place(r, *v, m, acc);
    *v = r[0];
}

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* v scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Stores v pointing the other way. */
static __inline__ void reverse(vu0_q *out, const vu0_q *v) {
    vu0_q r = *v;

    r = vu0_scale_xyz(r, vu0_const_x(0xBF800000));
    *out = r;
}

/* The step from a point to the next one; at gets the point. */
static __inline__ vu0_q step_from(vu0_q *at, vu0_q here, vu0_q next) {
    set_vec(at, &here);
    return vu0_sub_xyz(next, *at);
}

/* The step between two points. */
static __inline__ vu0_q between(const vu0_q *from, const vu0_q *to) {
    return vu0_sub_xyz(*to, *from);
}

/* Draws a ribbon along a line of points that faces the player's camera: a wide band and a narrower, brighter one over it, with
 * the picture running along the line. */
void camera_facing_ribbon_draw(Moby *moby, s32 opacity, vu0_q *points, s32 count) {
    Quad outer;
    Quad inner;
    vu0_q frame[4];
    Viewer *viewer;
    vu0_q wide, narrow, xy;
    s32 i, acc;
    u32 color;

    if (moby == 0 || moby->vars == 0) {
        return;
    }
    viewer = moby->vars->viewer;
    {
        s32 n;

        for (n = 3; n != -1; n--) {
        }
    }
    {
        s32 n;

        for (n = 3; n != -1; n--) {
        }
    }
    outer.regs[1] = texture_cache_get_tex0(0x2B, 1);
    outer.regs[3] = ((u64)opacity << 32) | 0x68;
    outer.regs[2] = 0xFF9000000260;
    outer.regs[0] = 0;
    outer.color[1] = 0x7FFFFFFF;
    outer.color[0] = 0x7FFFFFFF;
    color = 0x8000FF00;
    inner.regs[1] = texture_cache_get_tex0(0x2B, 1);
    inner.regs[2] = 0xFF9000000260;
    inner.regs[0] = 0;
    inner.regs[3] = ((u64)(opacity / 3) << 32) | 0x68;
    xy = vu0_pair_const_q(0, 0);
    wide = vu0_join(xy, vu0_pair_const_q(0x3D4CCCCD, 0x3F800000));
    narrow = vu0_join(xy, vu0_pair_const_q(0x3E4CCCCD, 0x3F800000));
    outer.color[1] = color;
    inner.color[0] = color;
    ribbon_points_extrapolate_end(points, count);
    quad_init_unit_square(&outer);
    quad_init_unit_square(&inner);
    outer.uv[0] = 0.0f;
    outer.uv[1] = 0.0f;
    outer.uv[2] = 0.0f;
    outer.uv[3] = 1.0f;
    outer.uv[4] = 1.0f;
    outer.uv[5] = 0.0f;
    outer.uv[6] = 1.0f;
    outer.uv[7] = 1.0f;
    inner.uv[0] = 0.0f;
    inner.uv[1] = 0.0f;
    inner.uv[2] = 0.0f;
    inner.uv[3] = 1.0f;
    inner.uv[4] = 0.33f;
    inner.uv[5] = 0.0f;
    inner.uv[6] = 0.33f;
    inner.uv[7] = 1.0f;
    {
        vu0_q here, at, eye, view, along, side, up;

        here = points[0];
        set_vec(&eye, &viewer->pos);
        along = unit_of(step_from(&at, here, points[1]));
        view = between(&here, &eye);
        side = unit_of(vu0_cross_acc(view, along, view, acc));
        up = vu0_cross_acc(along, side, along, acc);
        frame[0] = along;
        frame[1] = up;
        frame[2] = side;
        frame[3] = at;
    }
    outer.v[0] = wide;
    reverse(&outer.v[1], &wide);
    move(&outer.v[0], frame, &acc);
    move(&outer.v[1], frame, &acc);
    inner.v[0] = narrow;
    reverse(&inner.v[1], &narrow);
    move(&inner.v[0], frame, &acc);
    move(&inner.v[1], frame, &acc);
    for (i = 1; i < count - 1; i++) {
        vu0_q band, thin, here, at, eye, view, along, side, up;
        f32 from, to, size;

        size = 0.33f;
        set_vec(&band, &wide);
        outer.v[2] = band;
        reverse(&outer.v[3], &band);
        set_vec(&thin, &narrow);
        inner.v[2] = thin;
        reverse(&inner.v[3], &thin);
        here = points[i];
        set_vec(&eye, &viewer->pos);
        along = unit_of(step_from(&at, here, points[i + 1]));
        view = between(&here, &eye);
        side = unit_of(vu0_cross_acc(view, along, view, acc));
        up = vu0_cross_acc(along, side, along, acc);
        frame[0] = along;
        frame[1] = up;
        frame[2] = side;
        frame[3] = at;
        move(&outer.v[2], frame, &acc);
        move(&outer.v[3], frame, &acc);
        move(&inner.v[2], frame, &acc);
        move(&inner.v[3], frame, &acc);
        outer.color[3] = 0x7F7F7F7F;
        outer.color[2] = 0x7F7F7F7F;
        inner.color[3] = color;
        inner.color[2] = color;
        gfx_draw_textured_quad(quad_corners, &outer, 0, 0);
        gfx_draw_textured_quad(quad_corners, &inner, 0, 0);
        from = i * size;
        to = from + size;
        if (from >= 1.0f) {
            from -= 1.0f;
            to -= 1.0f;
        }
        inner.uv[0] = from;
        inner.uv[4] = to;
        inner.uv[2] = from;
        inner.uv[6] = to;
        outer.v[0] = outer.v[2];
        outer.v[1] = outer.v[3];
        inner.v[0] = inner.v[2];
        inner.v[1] = inner.v[3];
    }
}
