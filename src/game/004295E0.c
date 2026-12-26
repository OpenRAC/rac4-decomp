/* cflags: @divpad -mvu0-use-vf0-vf9 -fno-rerun-loop-opt */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q v[4];
    s32 color[4];
    f32 uv[8];
    u64 f70;
    u64 tex0;
    u64 f80;
    u64 alpha_register;
} ArcRibbonQuad;

extern s32 D_00221270;
extern vu0_q camera_position[];

extern u64 texture_cache_get_tex0(s32, s32);
extern void points_extrapolate_last(vu0_q *, s32);
extern void quad_init_unit_square(ArcRibbonQuad *);
extern void gfx_draw_textured_quad(void *, ArcRibbonQuad *, vu0_q *, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r;
    vu0_q *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* The cross product a x b. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* Fills in the frame of a piece: along it, up toward the eye, across it, and its place. */
static __inline__ void set_frame(vu0_q *m, vu0_q along, vu0_q side, vu0_q at, s32 *acc) {
    m[0] = along;
    m[1] = vu0_cross_acc(along, side, along, *acc);
    m[2] = side;
    m[3] = at;
}

/* Moves the corner *v from the frame m into the world. */
static __inline__ void place(vu0_q *v, const vu0_q *m, s32 *acc) {
    vu0_q saved[1];

    saved[0] = vu0_turn4_acc(*v, m, acc);
    *v = saved[0];
}

/* Stores a corner and the one on the other side of the ribbon. */
static __inline__ void corners(vu0_q *a, vu0_q *b, const vu0_q *edge) {
    vu0_q v = *edge, w = v;

    *a = v;
    vu0_scale_onto(w, vu0_const_x(0xBF800000));
    *b = w;
}

/* Draws an electric arc through a list of points as two ribbons that face the camera: a narrow bright core and a wide
 * glow with a scrolling texture. The two empty loops are the constructors of the pieces' corners. */
void electric_arc_ribbon_draw(s32 unused, s32 alpha, vu0_q *points, s32 count) {
    ArcRibbonQuad core, glow;
    vu0_q m[4];
    vu0_q low, high;
    vu0_q none;
    vu0_q to_eye;
    s32 red = 0x80FF0000;
    s32 i, n, acc;

    for (n = 3; n != -1; n--) {
    }
    for (n = 3; n != -1; n--) {
    }
    core.tex0 = texture_cache_get_tex0(0x2B, 1);
    core.f80 = 0x0000FF9000000260L;
    core.f70 = 0;
    core.alpha_register = ((u64)alpha << 32) | 0x68;
    core.color[1] = 0x7FFFFFFF;
    core.color[0] = 0x7FFFFFFF;
    glow.tex0 = texture_cache_get_tex0(0x2B, 1);
    glow.f70 = 0;
    glow.f80 = 0x0000FF9000000260L;
    glow.alpha_register = ((u64)(alpha / 3) << 32) | 0x68;
    none = vu0_pair_const_q(0, 0);
    low = vu0_join(none, vu0_pair_const_q(0x3D23D70A, 0x3F800000));
    high = vu0_join(none, vu0_pair_const_q(0x3E23D70A, 0x3F800000));
    core.color[1] = red;
    glow.color[0] = red;
    points_extrapolate_last(points, count);
    quad_init_unit_square(&core);
    quad_init_unit_square(&glow);
    core.uv[0] = 0.0f;
    core.uv[1] = 0.0f;
    core.uv[2] = 0.0f;
    core.uv[3] = 1.0f;
    core.uv[4] = 1.0f;
    core.uv[5] = 0.0f;
    core.uv[6] = 1.0f;
    core.uv[7] = 1.0f;
    glow.uv[0] = 0.0f;
    glow.uv[1] = 0.0f;
    glow.uv[2] = 0.0f;
    glow.uv[3] = 1.0f;
    glow.uv[4] = 0.33f;
    glow.uv[5] = 0.0f;
    glow.uv[6] = 0.33f;
    glow.uv[7] = 1.0f;
    {
        vu0_q eye = camera_position[0], from = points[0], to = points[1], at = from;
        vu0_q along, side;

        along = unit(vu0_sub_xyz(to, at));
        to_eye = vu0_sub_xyz(eye, from);
        /* FAKEMATCH: a dead store. While from still holds the point, gcse puts it in place of its copy, at. */
        from = to_eye;
        side = unit(cross(along, to_eye));
        set_frame(m, along, side, at, &acc);
    }
    corners(&core.v[0], &core.v[1], &low);
    place(&core.v[0], m, &acc);
    place(&core.v[1], m, &acc);
    corners(&glow.v[0], &glow.v[1], &high);
    place(&glow.v[0], m, &acc);
    place(&glow.v[1], m, &acc);
    for (i = 1; i < count - 1; i++) {
        f32 step, u, end;

        corners(&core.v[2], &core.v[3], &low);
        corners(&glow.v[2], &glow.v[3], &high);
        {
            vu0_q eye = camera_position[0], from = points[i], to = points[i + 1], at = from;
            vu0_q along, side;

            along = unit(vu0_sub_xyz(to, at));
            to_eye = vu0_sub_xyz(eye, from);
            /* FAKEMATCH: a dead store. While from still holds the point, gcse puts it in place of its copy, at. */
            from = to_eye;
            side = unit(cross(along, to_eye));
            set_frame(m, along, side, at, &acc);
        }
        place(&core.v[2], m, &acc);
        place(&core.v[3], m, &acc);
        place(&glow.v[2], m, &acc);
        step = 0.33f;
        place(&glow.v[3], m, &acc);
        core.color[3] = 0x7F7F7F7F;
        core.color[2] = 0x7F7F7F7F;
        glow.color[3] = red;
        glow.color[2] = red;
        gfx_draw_textured_quad(&D_00221270, &core, 0, 0);
        gfx_draw_textured_quad(&D_00221270, &glow, 0, 0);
        u = i * step;
        end = u + step;
        if (u >= 1.0f) {
            u -= 1.0f;
            end -= 1.0f;
        }
        glow.uv[0] = u;
        glow.uv[4] = end;
        glow.uv[2] = u;
        glow.uv[6] = end;
        core.v[0] = core.v[2];
        core.v[1] = core.v[3];
        glow.v[0] = glow.v[2];
        glow.v[1] = glow.v[3];
    }
}
