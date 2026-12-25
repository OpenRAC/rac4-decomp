/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* A point of a texture. */
typedef struct {
    f32 x, y;
} Vec2;

/* Such a point, and the two words it is handed over as. */
typedef union {
    Vec2 point;
    struct {
        u32 low, high;
    } words;
} Centre;

/* The settings of a kind of object. */
typedef struct {
    s32 texture;
    s32 color;
    s32 period_x;
    s32 period_y;
    f32 near_size;
    f32 far_size;
    f32 near_zoom;
    f32 far_zoom;
    u8 pad20[8];
} Kind;

extern s32 game_frame_count;
extern vu0_q *D_00222590;
extern s32 *D_00222594;
extern Vec2 *D_00222598;
extern s32 D_002225A8;
extern Kind D_0039D600[];
extern f32 D_003A6720[];
extern f32 D_003A6750[];
extern void *libc_memset(void *, s32, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern void func_0044DDA0(void *, f32, f32, u64, s32, Vec2 *);
extern s32 func_00452D98(void *, vu0_q *, f32, f32);
extern s32 color_mix(s32, s32, f32);
extern f32 lerp_float(f32, f32, f32);
extern void points_rotate_about_center(void *, f32, u64, s32, Vec2 *);
extern void offset_float_pairs(void *, s32, Vec2 *, f32, f32);

/* Scales texture coordinates about a centre. */
static __inline__ void scale_points(void *strip, Centre centre, f32 x, f32 y, s32 count, Vec2 *points) {
    func_0044DDA0(strip, x, y, (u64)centre.words.high << 32 | centre.words.low, count, points);
}

/* Scales the texture coordinates of the strip that is being drawn. */
static __inline__ void scale_strip(Centre centre, f32 scale, s32 count) {
    scale_points(&D_00222590, centre, scale, scale, count, D_00222598);
}

/* Turns texture coordinates about a centre. */
static __inline__ void turn_points(void *strip, Centre centre, f32 angle, s32 count, Vec2 *points) {
    points_rotate_about_center(strip, angle, (u64)centre.words.high << 32 | centre.words.low, count, points);
}

/* Turns the texture coordinates of the strip that is being drawn. */
static __inline__ void turn_strip(Centre centre, f32 angle, s32 count) {
    turn_points(&D_00222590, centre, angle, count, D_00222598);
}

/* A vector turned by four rows. */
static __inline__ void turn(vu0_q *out, vu0_q v, const vu0_q *m) {
    vu0_q turned[1];

    turned[0] = vu0_turn4(v, m);
    *out = turned[0];
}

/* Draws the glow of a kind of object around a place: a fan of eleven points whose rim is clear, with a texture that slides and
 * turns. */
void func_L02_00402DF0(vu0_q *rows, s32 index, f32 size, f32 angle) {
    vu0_q m[4];
    Centre centre;
    Centre slide;
    Kind *kind = &D_0039D600[index];
    f32 square = size * size;
    Vec2 *at;
    f32 radius;
    f32 zoom;
    s32 color, edge;
    s32 n;
    s32 i;

    m[0] = rows[0];
    m[1] = rows[1];
    m[2] = rows[2];
    m[3] = rows[3];
    rows = m;
    radius = lerp_float(kind->near_size, kind->far_size, square);
    if (func_00452D98(&D_002225A8, &m[3], 1000.0f, radius) == -1) {
        return;
    }
    libc_memset(&centre, 0, 8);
    n = 0;
    color = color_mix(kind->color & 0xFF000000, kind->color, size);
    edge = color & 0xFFFFFF;
    at = &slide.point;
    {
        vu0_q axes[4];
        vu0_q offset = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0, 0x3F800000));

        axes[0] = vu0_scale_xyz(rows[1], vu0_float_x(radius));
        axes[1] = vu0_scale_xyz(rows[2], vu0_float_x(radius));
        axes[2] = rows[0];
        axes[3] = rows[3];
        for (i = 0; i < 11; i++) {
            D_00222590[n] = rows[3];
            D_00222594[n] = color;
            D_00222598[n] = centre.point;
            n++;
            offset = vu0_set_xy(offset, vu0_join(vu0_load_pair(D_003A6720[i], D_003A6750[i]), vu0_pair_const_q(0, 0)));
            turn(&D_00222590[n], offset, axes);
            D_00222594[n] = edge;
            D_00222598[n] = *(Vec2 *)&offset;
            n++;
        }
    }
    zoom = lerp_float(kind->near_zoom, kind->far_zoom, square);
    {
        scale_strip(centre, zoom, n);
    }
    if (kind->period_x) {
        slide.point.x = (f32)game_frame_count / (f32)kind->period_x;
    } else {
        slide.point.x = 0;
    }
    if (kind->period_y) {
        slide.point.y = (f32)game_frame_count / (f32)kind->period_y;
    } else {
        slide.point.y = 0;
    }
    {
        turn_points(&D_00222590, centre, angle, 1, at);
    }
    slide.point.x -= (s32)slide.point.x;
    slide.point.y -= (s32)slide.point.y;
    offset_float_pairs(&D_00222590, n, D_00222598, slide.point.x, slide.point.y);
    turn_strip(slide, angle, n);
    gs_set_blend_mode(&D_00222590, 0, 1, 1);
    gs_set_texture(&D_00222590, kind->texture);
    draw_buffers_submit(&D_00222590, n, 1, 1);
}
