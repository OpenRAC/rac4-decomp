/* Not matching yet: SIZE ours 592 / disc 604 (tools/try_func.py func_00495518 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Node;
typedef struct { s32 count; s32 pad[3]; Node nodes[1]; } SplinePath;
typedef int Quad __attribute__((mode(TI)));

static __inline__ s32 after(const SplinePath *spline, s32 node) {
    s32 next = node + 1;

    if (next >= spline->count) next %= spline->count;
    return next;
}

static __inline__ vu0_q way(const SplinePath *spline, s32 node) {
    return vu0_sub_xyz(*(vu0_q *)&spline->nodes[after(spline, node)], *(vu0_q *)&spline->nodes[node]);
}

/* Moves a point along a spline by a signed distance and writes it; returns 1 past the end of a path. */
s32 func_00495518(SplinePath *spline, Quad *out, s32 *segment, f32 *offset, s32 wrap, f32 distance) {
        s32 direction = 1;
    s32 passed_end = 0;
    s32 node;
    f32 old_offset;
    s32 leaves_segment;
    s32 next;
    s32 here;
    s32 there;
    vu0_q delta;
    if (distance < 0.0f) {
        distance = -distance;
        direction = -1;
    }
    node = *segment;
    while (distance != 0.0f) {
        if (node == spline->count - 1 && !wrap) break;
        leaves_segment = direction == 1 ? spline->nodes[node].w < *offset + distance : *offset < distance;
        old_offset = *offset;
        next = node + direction;
        if (leaves_segment) {
            if (next >= spline->count || next < 0) next = (next + spline->count) % spline->count;
            if (direction == 1) {
                distance -= spline->nodes[*segment].w - old_offset;
                *offset = 0.0f;
                distance = distance < *offset ? *offset : distance;
            } else {
                distance -= old_offset;
                *offset = spline->nodes[next].w;
            }
            if ((direction == 1 && *segment == spline->count - 1) || (direction == -1 && *segment == 0)) passed_end = 1;
            *segment = next;
        } else {
            *offset = direction == 1 ? old_offset + distance : old_offset - distance;
            distance = 0.0f;
        }
        node = *segment;
    }
    *out = *(Quad *)&spline->nodes[node];
    if (*segment == spline->count - 1 && !wrap) {
        if (direction == -1) {
            *segment = 0;
            *out = *(Quad *)&spline->nodes[0];
            *offset = 0.0f;
        }
        return 1;
    }
    here = *segment;
    there = after(spline, here);
    delta = vu0_sub_xyz(*(vu0_q *)&spline->nodes[there], *(vu0_q *)&spline->nodes[here]);
    delta = vu0_resize_at(&delta, *offset);
    *(vu0_q *)out = vu0_add_xyz(*(vu0_q *)out, delta);
    return passed_end;
}
