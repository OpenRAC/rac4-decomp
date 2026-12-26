/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

/* A path: its first quadword holds the number of nodes, the nodes follow. The w of a node is the length of the way to the next one. */
typedef union {
    vu0_q q;
    s32 count;
} Node;

/* Moves a point along a path by a signed distance and writes it; returns 1 when it passed or reached the end of the path. */
s32 path_step_point_by_distance(Node *path, vu0_q *out, s32 *segment, f32 *offset, s32 wrap, f32 distance) {
    s32 passed_end = 0;
    s32 direction = 1;
    s32 node;
    f32 old;
    s32 next;
    s32 here;
    s32 there;
    vu0_q from;
    vu0_q step;

    if (distance < 0.0f) {
        distance = -distance;
        direction = -1;
    }
    node = *segment;
    while (distance != 0.0f) {
        if (node == path->count - 1 && !wrap) {
            break;
        }
        next = direction == 1 ? vu0_lane_w(path[node + 1].q) < *offset + distance : *offset < distance;
        old = *offset;
        if (next) {
            next = node + direction;
            if (next >= path->count || next < 0) {
                next = (next + path->count) % path->count;
            }
            if (direction == 1) {
                distance -= vu0_lane_w(path[*segment + 1].q) - old;
                *offset = 0.0f;
                distance = distance < *offset ? *offset : distance;
            } else {
                distance -= old;
                *offset = vu0_lane_w(path[next + 1].q);
            }
            if ((direction == 1 && *segment == path->count - 1) || (direction == -1 && *segment == 0)) {
                passed_end = 1;
            }
            *segment = next;
        } else {
            *offset = direction == 1 ? old + distance : old - distance;
            distance = 0.0f;
        }
        node = *segment;
    }
    *out = path[node + 1].q;
    if (*segment == path->count - 1 && !wrap) {
        if (direction == -1) {
            *segment = 0;
            *out = path[1].q;
            *offset = 0.0f;
        }
        return 1;
    }
    here = *segment;
    there = here + 1;
    if (there >= path->count) {
        there %= path->count;
    }
    from = path[here + 1].q;
    step = vu0_sub_xyz(path[there + 1].q, from);
    step = vu0_resize_at(&step, *offset);
    *out = vu0_add_xyz(*out, step);
    return passed_end;
}
