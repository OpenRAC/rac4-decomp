/* cflags: -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q q;
} Vector;

/* How far the sheet has come down (0 to 1), where its texture starts and ends, its texture and colour, and its middle. */
typedef struct {
    u8 pad0[8];
    f32 level;
    u8 padC[4];
    f32 start;
    f32 end;
    s32 texture;
    s32 color;
    u8 pad20[0x10];
    Vector place;
} Vars;

typedef struct {
    u8 pad0[0x24];
    f32 size;
} Class;

typedef struct {
    u8 pad0[0x24];
    Class *class;
    u8 pad28[0x48];
    f32 scale;
    u8 pad74[0x38];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    f32 x;
    f32 y;
} Pair;

/* The quad that is being drawn: its corners, colours and texture coordinates. */
extern vu0_q *quad_corners[1];
extern s32 *quad_colors[1];
extern Pair *quad_uvs[1];
extern u8 strip_texcoord_sets[];
extern u64 texture_cache_get_tex0(s32, s32);
extern void gs_set_tex0_cached(void *, u64);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit_quad(void *, s32);

/* Gives the four corners of the quad one colour. */
static __inline__ void set_colors(s32 color) {
    quad_colors[0][0] = color;
    quad_colors[0][1] = color;
    quad_colors[0][2] = color;
    quad_colors[0][3] = color;
}

static __inline__ f32 clamp1(f32 v) {
    return v > 1.0f ? 1.0f : v;
}

static __inline__ f32 clamp0(f32 v) {
    return v < 0.0f ? 0.0f : v;
}

/* Entry index of a table of texture coordinates. */
static __inline__ u8 *entry(u8 *table, s32 index) {
    return table + index * 0x20;
}

/* The vector steps of the sheet, each with its result behind a pointer. */
static __inline__ void add(vu0_q *out, vu0_q a, vu0_q b) {
    *out = vu0_add_xyz(a, b);
}

static __inline__ void subtract(vu0_q *out, vu0_q a, vu0_q b) {
    *out = vu0_sub_xyz(a, b);
}

static __inline__ void scale_by(vu0_q *out, vu0_q v, f32 by) {
    *out = vu0_scale_xyz(v, vu0_float_x(by));
}

/* The point a distance along a direction. */
static __inline__ void go_along(vu0_q *out, vu0_q from, vu0_q direction, f32 distance) {
    vu0_q way, point;

    scale_by(&way, direction, distance);
    add(&point, from, way);
    *out = point;
}

/* The corners on either side of a point. */
static __inline__ void put_left(vu0_q *corner, vu0_q middle, vu0_q side) {
    vu0_q point;

    add(&point, middle, side);
    *corner = point;
}

static __inline__ void put_right(vu0_q *corner, vu0_q middle, vu0_q side) {
    vu0_q point;

    subtract(&point, middle, side);
    *corner = point;
}

/* Draws an upright sheet in front of an object in up to three bands: the part above the level that has been reached from the
 * top, a narrow dark band about that level and the part below it, each with its share of the texture; then a faint sheet
 * over all of it. */
void moby_sheet_draw(Moby *moby) {
    Vector point;
    Vars *pvars = moby->vars;
    s32 shown = 0;
    f32 scale;
    f32 wide;
    f32 tall;
    s32 i;

    if (pvars->level - 0.05f > 0.0f) {
        shown = 1;
    }
    if (pvars->level + 0.05f > 0.0f && pvars->level - 0.05f < 1.0f) {
        shown |= 2;
    }
    if (pvars->level + 0.05f < 1.0f) {
        shown |= 4;
    }
    scale = moby->scale / moby->class->size;
    point = pvars->place;
    wide = scale * 17.5f;
    tall = scale * 9.3f;
    point.q = vu0_add_xyz(point.q, vu0_scale_xyz(moby->basis[0], vu0_float_x(scale * 0.25f)));
    for (i = 0; i < 3; i++) {
        f32 from;
        f32 to;

        if (((shown >> i) ^ 1) & 1) {
            continue;
        }
        gs_set_tex0_cached(&quad_corners, texture_cache_get_tex0(pvars->texture, 1));
        gs_set_blend_mode(&quad_corners, i != 1, 1, 1);
        set_colors(i == 1 ? 0x7F1F1F1F : pvars->color);
        quad_uvs[0][0].x = quad_uvs[0][2].x = i == 1 ? 0.95f : 1.0f;
        quad_uvs[0][1].x = quad_uvs[0][3].x = i == 1 ? 0.05f : 0.0f;
        from = pvars->level - 0.05f;
        from = clamp0(from);
        to = pvars->level + 0.05f;
        to = clamp1(to);
        if (i == 0) {
            vu0_q top, low, side;

            quad_uvs[0][0].y = quad_uvs[0][1].y = pvars->start;
            quad_uvs[0][2].y = quad_uvs[0][3].y = from * pvars->end;
            go_along(&top, point.q, moby->basis[2], tall);
            scale_by(&side, moby->basis[1], wide);
            put_left(&quad_corners[0][0], top, side);
            put_right(&quad_corners[0][1], top, side);
            go_along(&low, point.q, moby->basis[2], (0.5f - from) * 2.0f * tall);
            put_left(&quad_corners[0][2], low, side);
            put_right(&quad_corners[0][3], low, side);
        } else if (i == 1) {
            vu0_q top, low, side;

            quad_uvs[0][0].y = quad_uvs[0][1].y = from * pvars->end;
            quad_uvs[0][2].y = quad_uvs[0][3].y = to * pvars->end;
            go_along(&top, point.q, moby->basis[2], (0.5f - from) * 2.0f * tall);
            scale_by(&side, moby->basis[1], wide);
            put_left(&quad_corners[0][0], top, side);
            put_right(&quad_corners[0][1], top, side);
            go_along(&low, point.q, moby->basis[2], (0.5f - to) * 2.0f * tall);
            put_left(&quad_corners[0][2], low, side);
            put_right(&quad_corners[0][3], low, side);
        } else {
            vu0_q top, low, side;

            quad_uvs[0][0].y = quad_uvs[0][1].y = to * pvars->end;
            quad_uvs[0][2].y = quad_uvs[0][3].y = pvars->end;
            top = vu0_add_xyz(point.q, vu0_scale_here(moby->basis[2], vu0_float_x((0.5f - to) * 2.0f * tall)));
            side = vu0_scale_here(moby->basis[1], vu0_float_x(wide));
            low = vu0_sub_xyz(point.q, vu0_scale_here(moby->basis[2], vu0_float_x(tall)));
            put_left(&quad_corners[0][0], top, side);
            put_right(&quad_corners[0][1], top, side);
            put_left(&quad_corners[0][2], low, side);
            put_right(&quad_corners[0][3], low, side);
        }
        draw_buffers_submit_quad(&quad_corners, 1);
    }
    gs_set_texture(&quad_corners, 0x1C);
    gs_set_blend_mode(&quad_corners, 0, 1, 1);
    set_colors(0x0AFFFFFF);
    {
        Pair *from = (Pair *)entry(strip_texcoord_sets, 1);
        vu0_q up, top, low, side;
        s32 j;

        for (j = 0; j < 4; j++) {
            quad_uvs[0][j].x = from[j].x;
            quad_uvs[0][j].y = from[j].y * 2.2f;
        }
        up = vu0_scale_xyz(moby->basis[2], vu0_float_x(tall));
        side = vu0_scale_xyz(moby->basis[1], vu0_float_x(wide));
        top = vu0_add_xyz(point.q, up);
        quad_corners[0][0] = vu0_add_xyz(top, side);
        quad_corners[0][1] = vu0_sub_xyz(top, side);
        low = vu0_sub_xyz(point.q, up);
        quad_corners[0][2] = vu0_add_xyz(low, side);
        quad_corners[0][3] = vu0_sub_xyz(low, side);
    }
    draw_buffers_submit_quad(&quad_corners, 1);
}
