/* cflags: @divpad -mvu0-use-vf0-vf7 -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x244];
    Moby *first;
    u8 pad248[0x2A4 - 0x248];
    Moby *next;
    s32 time;
    u8 pad2AC[0x2C0 - 0x2AC];
    vu0_q points[5];
    vu0_q sides[6];
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
};

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    vu0_q *points;
    s32 *colors;
} Strip;

extern Strip quad_corners;
extern struct {
    TexCoord *value;
} quad_uvs;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);

/* The point at t between a and b. */
static __inline__ vu0_q between(vu0_q a, vu0_q b, vu0_q t) {
    return vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(b, a), t), a);
}

/* Sets the place in the texture of a corner. */
static __inline__ void put_texcoord(s32 n, f32 u, f32 v) {
    quad_uvs.value[n].u = u;
    quad_uvs.value[n].v = v;
}

/* Sets the colour of a corner. */
static __inline__ void put_color(s32 n, s32 color) {
    quad_corners.colors[n] = color;
}

/* Puts a corner width (negative for the other side) along across from a place. */
static __inline__ void put_at(vu0_q *out, vu0_q place, const vu0_q *across, f32 width) {
    *out = vu0_add_xyz(place, vu0_scale_xyz(*across, vu0_float_x(width)));
}

/* Puts the first two corners, width to each side of a place. */
static __inline__ void put_first(vu0_q place, vu0_q across, const f32 *width) {
    quad_corners.points[0] = vu0_add_xyz(place, vu0_scale_xyz(across, vu0_float_x(*width)));
    quad_corners.points[1] = vu0_add_xyz(place, vu0_scale_xyz(across, vu0_float_x(-*width)));
}

/* Draws the tail of each follower as a tapering ribbon through its recent positions. */
void flyer_draw_tails(Moby *moby) {
    f32 step = -0.075f;
    s32 white = -1;
    Moby *member = moby->vars->first;

    gs_set_blend_mode(&quad_corners, 3, 1, 1);
    gs_set_texture(&quad_corners, 13);
    while (member != 0) {
        Vars *vars = member->vars;
        f32 width = 0.3f;
        vu0_q side = member->basis[1], position = member->position, t;
        s32 i;

        t = vu0_float_x(1.0f - vars->time / 10.0f);
        member = vars->next;
        put_first(position, side, &width);
        put_texcoord(0, 0, 0);
        put_texcoord(1, 0, 1.0f);
        put_color(0, white);
        put_color(1, white);
        for (i = 1; i < 5; i++) {
            s32 left = i * 2;
            s32 right = left + 1;
            vu0_q across, way, place;
            f32 u;

            side = *(vars->sides + i);
            position = *(vars->points + i);
            way = between(side, *(vars->sides + i + 1), t);
            place = between(position, *(vars->points + i + 1), t);
            across = way;
            vu0_normalize(&across);
            put_at(&quad_corners.points[left], place, &across, width);
            put_at(&quad_corners.points[right], place, &across, -width);
            u = 0;
            if (i & 1) {
                u = 1.0f;
            }
            put_texcoord(left, u, 0);
            put_texcoord(right, u, 1.0f);
            put_color(left, white);
            put_color(right, white);
            width += step;
        }
        quad_corners.points[8] = vu0_scale_xyz(vu0_add_xyz(quad_corners.points[8], quad_corners.points[9]), vu0_const_x(0x3F000000));
        quad_uvs.value[8].u = 0;
        quad_uvs.value[8].v = 0.5f;
        put_color(8, white);
        draw_buffers_submit(&quad_corners, 9, 1, 1);
    }
}
