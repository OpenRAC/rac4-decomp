/* cflags: @divpad -G16 -fno-strict-aliasing -ffast-math -fno-rerun-loop-opt -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    s32 color;
    f32 x, y, z;
    f32 u, v;
    f32 stepU, stepV;
    f32 glow;
    f32 start;
    f32 bend;
} Ring;

typedef struct {
    vu0_q *points;
    s32 *colors;
    TexCoord *coords;
    vu0_q *work;
} DrawContext;

extern DrawContext quad_corners;
extern vu0_q camera_position[4];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern s32 color_mix(s32, s32, f32);
extern void matrix_make_rotation_x(vu0_q *, f32);

/* A point turned and moved by a matrix. */
static __inline__ vu0_q placed(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* Stores a ring's corner, turned and moved by a matrix. */
static __inline__ void put_corner(vu0_q *out, const vu0_q *corner, const vu0_q *m) {
    *out = placed(*corner, m);
}

/* A vector scaled to length 1. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* Turns a vector by a matrix in place. */
static __inline__ void spin(vu0_q *v, const vu0_q *m) {
    *v = vu0_turn_self(*v, m);
}

/* The scalar product of two vectors. */
static __inline__ f32 dot(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[1], sum;
    s32 acc;

    sum = vu0_sum_acc(vu0_mul(*a, *b), vu0_ones(), acc);
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* A vector scaled to length 1, as an expression: the place it is stored to is worked out first. */
#define UNIT(value) __extension__({ vu0_q v_ = (value); vu0_normalize(&v_); v_; })

/* The bits of a ring's colour that its far side keeps. */
static __inline__ s32 faint(const Ring *ring, s32 kind) {
    switch (kind) {
    case 0:
    case 1:
    case 5:
    case 9:
        return ring->color & ~0xFFFFFF;
    default:
        return ring->color & 0xFFFFFF;
    }
}

/* Two pairs of floats as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* The way from b to a. */
static __inline__ void subtract(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

/* Draws a tube: rings of points round the first axis of a matrix, joined two by two into strips. Where a ring glows, a
 * corner's colour depends on how far the surface there turns away from the camera. */
void draw_glow_tube(void *unused, const vu0_q *m, Ring *rings, s32 count, s32 texture, f32 u, f32 v, s32 kind,
                       s32 sides, s32 last) {
    TexCoord place, step;
    vu0_q turn[3];
    s32 most;
    s32 total;
    vu0_q size;
    vu0_q *points, *ways;
    vu0_q across, rim, sight, corner;
    f32 part, much, glow;
    Ring *next;
    vu0_q *far;
    s32 i, j, k, dim;

    if (count < 2) {
        return;
    }
    most = 64;
    sides = most < sides ? most : sides;
    if (sides < 3) {
        return;
    }
    part = 1.0f / sides;
    total = (sides + 1) * 2;
    points = quad_corners.work;
    ways = points + 128;
    matrix_make_rotation_x(turn, part * -6.2831855f);
    across = join(vu0_pair_const_q(0, 0x3F800000), vu0_pair_const_q(0x3F800000, 0));
    gs_set_texture(&quad_corners, texture);
    gs_set_blend_mode(&quad_corners, kind, 1, 1);
    {
        vu0_q *near;
        vu0_q first, second;
        s32 row; /* the place in the rows of points and ways; i counts the texture steps */

        next = &rings[1];
        near = points;
        far = points + 64;

        dim = faint(rings, kind);
        second = join(vu0_load_pair(next->x, next->y), vu0_load_pair(next->z, 0));
        size = second;
        rim = join(vu0_pair_const_q(0x3F800000, 0), vu0_pair_const_q(0x3F800000, 0x3F800000));
        first = join(vu0_load_pair(rings->x, rings->y), vu0_load_pair(rings->z, 0));
        place.u = rings->u + u;
        place.v = rings->v + v;
        step.u = rings->stepU * part;
        step.v = rings->stepV * part;
        for (i = 0, j = 0, row = 0; j < total; j += 2, row++, i++) {
            f32 t = i;

            quad_corners.coords[j].u = place.u + step.u * t;
            quad_corners.coords[j].v = place.v + step.v * t;
            corner = vu0_mul_xyz(rim, first);
            put_corner(&near[row], &corner, m);
            quad_corners.points[j] = near[row];
            corner = vu0_mul_xyz(rim, second);
            put_corner(&far[row], &corner, m);
            if (rings->glow != 0.0f || next->glow != 0.0f) {
                ways[row] = UNIT(vu0_sub_xyz(near[row], far[row]));
            }
            if (rings->glow != 0.0f) {
                vu0_q normal, side;
                s32 acc;

                corner = vu0_mul(rim, across);
                corner = placed(corner, m);
                side = vu0_cross_acc(m[0], corner, m[0], acc);
                normal = unit(vu0_cross_acc(ways[row], side, ways[row], acc));
                {
                    vu0_q at = near[row], eye = camera_position[0];

                    sight = vu0_sub_xyz(at, eye);
                }
                if (rings->bend != 0.0f) {
                    much = dot(&sight, &ways[row]);
                    much *= rings->bend - 1.0f;
                    sight = vu0_add_xyz(sight, vu0_scale_xyz(ways[row], vu0_float_x(much)));
                }
                vu0_normalize(&sight);
                much = fabs_asm(dot(&normal, &sight));
                glow = (much - rings->start) * rings->glow;
                glow = glow > 1.0f ? 1.0f : glow;
                glow = glow < 0.0f ? 0.0f : glow;
                quad_corners.colors[j] = color_mix(dim, rings->color, glow);
            } else {
                quad_corners.colors[j] = rings->color;
            }
            spin(&rim, turn);
        }
    }
    for (k = 1; k < count; k++) {
        Ring *ring;
        vu0_q *near;
        vu0_q *edges;
        vu0_q *before;

        ring = &rings[k];
        near = points + (k & 1) * 64;
        edges = ways + (k & 1) * 64;
        next = k < count - 1 ? ring + 1 : NULL;
        far = points + ((k & 1) ^ 1) * 64;
        before = ways + ((k & 1) ^ 1) * 64;

        dim = faint(ring, kind);
        rim = join(vu0_pair_const_q(0x3F800000, 0), vu0_pair_const_q(0x3F800000, 0x3F800000));
        if (next != NULL) {
            size = join(vu0_load_pair(next->x, next->y), vu0_load_pair(next->z, 0));
        }
        place.u = ring->u + u;
        place.v = ring->v + v;
        step.u = ring->stepU * part;
        step.v = ring->stepV * part;
        for (i = 0, j = k & 1; j < total; j += 2, i++) {
            f32 t = i;

            quad_corners.coords[j].u = place.u + step.u * t;
            quad_corners.coords[j].v = place.v + step.v * t;
            quad_corners.points[j] = near[i];
            if (next != NULL) {
                corner = vu0_mul_xyz(rim, size);
                put_corner(&far[i], &corner, m);
                if (ring->glow != 0.0f || next->glow != 0.0f) {
                    edges[i] = UNIT(vu0_sub_xyz(near[i], far[i]));
                }
            }
            if (ring->glow != 0.0f) {
                vu0_q normal, side, edge, at;
                s32 acc;

                {
                    const vu0_q *way = &before[i];

                    /* FAKEMATCH: this store is dead, the same place is read again for the line of sight. loop.c starts
                     * the reduced addresses in the order of the values that lead their groups, and i * 16 leads its
                     * group from here, as on the disc, only if two addresses of this block are made from it (a value
                     * with one use may not lead). flow.c deletes the read. */
                    at = near[i];
                    if (next != NULL) {
                        edge = vu0_lerp_acc(*way, edges[i], vu0_const_x(0x3F000000), acc);
                    } else {
                        edge = *way;
                    }
                }
                corner = vu0_mul(rim, across);
                corner = placed(corner, m);
                side = vu0_cross_acc(m[0], corner, m[0], acc);
                normal = unit(vu0_cross_acc(edge, side, edge, acc));
                {
                    vu0_q eye = camera_position[0];

                    at = near[i];
                    subtract(&sight, &at, &eye);
                }
                if (ring->bend != 0.0f) {
                    vu0_normalize(&edge);
                    much = dot(&sight, &edge);
                    much *= ring->bend - 1.0f;
                    sight = vu0_add_xyz(sight, vu0_scale_xyz(edge, vu0_float_x(much)));
                }
                vu0_normalize(&sight);
                much = fabs_asm(dot(&normal, &sight));
                glow = (much - ring->start) * ring->glow;
                glow = glow > 1.0f ? 1.0f : glow;
                glow = glow < 0.0f ? 0.0f : glow;
                quad_corners.colors[j] = color_mix(dim, ring->color, glow);
            } else {
                quad_corners.colors[j] = ring->color;
            }
            spin(&rim, turn);
        }
        draw_buffers_submit(&quad_corners, total, 1, last);
    }
}
