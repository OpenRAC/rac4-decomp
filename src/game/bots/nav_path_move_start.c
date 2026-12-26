/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q position, start, end;
    s32 unused, mask;
    f32 reach;
    u16 next, node;
} Path;

/* A path that can follow a track: the point of the track it is at and the one it goes to, -1 off the track. */
typedef struct {
    Path base;
    s16 point, goal;
} TrackPath;

typedef union {
    s32 count;
    vu0_q points[1];
} Track;

typedef struct {
    u16 kind, flags;
    u8 pad04[0xC];
    vu0_q position;
} Node;

typedef struct {
    u16 pad0, flags;
    u8 pad4[4];
} Link;

typedef struct {
    u8 pad00[0x3018];
    Node *nodes;
    u8 pad301C[0x3028 - 0x301C];
    Link *links;
} Graph;

extern Graph *nav_graph;
extern Track *level_splines[];

extern s32 nav_node_get_type(s32);
extern s32 nav_node_get_spline_index(s32);
extern u16 nav_point_get_node(void *);
extern void nav_point_set_node(vu0_q *, vu0_q *, s32);
extern void nav_node_get_position(s32, vu0_q *);
extern void nav_path_set_start_point(vu0_q *, vu0_q *);
extern s32 shape_contains_point(Node *, vu0_q *, vu0_q *);
extern f32 shape_scaled_distance_squared(Node *, vu0_q *, vu0_q *);

/* The squared length of a vector. */
static __inline__ f32 square(vu0_q v) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Whether the square of a vector's length is under a limit. */
static __inline__ s32 is_under(vu0_q v, f32 limit) {
    s32 under = 1;

    if (!(square(v) < limit)) {
        under = 0;
    }
    return under;
}

/* Leaves the track: the start of the path is the place, in the path's own node. */
static __inline__ void leave_track(Path *path, vu0_q *place) {
    TrackPath *follower = (TrackPath *)path;

    follower->goal = -1;
    follower->point = -1;
    nav_point_set_node(&path->start, place, path->node);
}

/* Goes one point on towards the goal on the track, or leaves the track there. */
static __inline__ void step(Path *path, vu0_q *place) {
    TrackPath *follower = (TrackPath *)path;

    if (follower->goal < follower->point) {
        follower->point--;
    } else if (follower->point < follower->goal) {
        follower->point++;
    } else {
        leave_track(path, place);
    }
}

/*
 * Puts the start of a path at a place and finds the node it stands in: along a track point by point, or the
 * nearer one of the path's last node and the next one.
 */
s32 nav_path_move_start(Path *path, vu0_q *place) {
    TrackPath *follower = (TrackPath *)path;
    u16 current;

    if (!nav_graph) {
        path->position = *place;
        return 1;
    }
    if (nav_node_get_type(path->node) == 5 && follower->point < 0) {
        Track *track = level_splines[nav_node_get_spline_index(path->node)];

        if (square(vu0_sub_xyz(*place, track->points[1])) < square(vu0_sub_xyz(*place, *(track->points + track->count)))) {
            follower->point = 0;
        } else {
            follower->point = track->count - 1;
        }
        current = path->node;
    } else {
        current = nav_point_get_node(&path->start);
    }
    if (follower->point >= 0) {
        if (nav_node_get_spline_index(current) >= 0) {
            Track *track = level_splines[nav_node_get_spline_index(current)];

            nav_point_set_node(&path->start, place, current);
            if (current != path->node) {
                vu0_q target;
                s32 last;

                nav_node_get_position(path->node, &target);
                last = follower->goal;
                if (square(vu0_sub_xyz(target, track->points[1])) > square(vu0_sub_xyz(target, *(track->points + track->count)))) {
                    follower->goal = track->count - 1;
                } else {
                    follower->goal = 0;
                }
                if (last >= 0 && last != follower->goal) {
                    step(path, place);
                }
            }
            if ((u8)is_under(vu0_sub_xyz((track->points + follower->point)[1], *place), path->reach)) {
                step(path, place);
            }
        } else {
            leave_track(path, place);
        }
    } else if (current != 0xFFFF && path->node != 0xFFFF && path->next != 0xFFFF) {
        Node *from = &nav_graph->nodes[current];
        Node *to = &nav_graph->nodes[path->node];
        Link *link = &nav_graph->links[path->next];

        if (~(link->flags & from->flags & to->flags) & 1) {
            nav_path_set_start_point(&path->start, place);
        } else {
            vu0_q local;
            u32 chosen = current;
            s32 inside = shape_contains_point(from, place, &local);
            f32 far;

            if (inside) {
                far = square(vu0_sub_xyz(*place, from->position));
            } else {
                far = shape_scaled_distance_squared(from, place, &local);
            }
            if (shape_contains_point(to, place, &local)) {
                if (!inside || (u8)is_under(vu0_sub_xyz(*place, to->position), far)) {
                    chosen = path->node;
                }
            } else if (!inside && shape_scaled_distance_squared(to, place, &local) < far) {
                chosen = path->node;
            }
            nav_point_set_node(&path->start, place, chosen);
        }
    } else {
        nav_path_set_start_point(&path->start, place);
    }
    return 1;
}
