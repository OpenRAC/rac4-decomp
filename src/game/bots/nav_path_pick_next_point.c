/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q next_point, position, destination;
    s32 f30;
    u8 pad34[8];
    u16 next_link, next_node;
    s16 spline_index;
    f32 f44;
} NavPath;

typedef struct {
    u16 target_node, link_id, f4, flags;
} NavLink;

typedef struct {
    s32 f0;
    u16 first_link;
    s16 link_count;
    u8 pad8[0x18];
} NavNode;

typedef struct {
    u8 pad0[0x3018];
    NavNode *nodes;
    s32 f301C;
    NavLink *links;
} NavGraph;

extern NavGraph *nav_graph;
extern vu0_q *level_splines[];
extern f32 spline_segment_crossing_fraction(vu0_q, vu0_q, s32, s32);
extern s32 nav_node_get_flags(s32);
extern void nav_node_get_position(s32, vu0_q *);
extern s32 nav_node_get_spline_index(s32);
extern s32 nav_link_get_type(s32);
extern s32 nav_link_get_spline_index(s32);
extern u16 nav_point_get_node(vu0_q *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;
    vu0_q *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Picks the next point on the way through the regions of the path graph; returns 0. */
s32 nav_path_pick_next_point(NavPath *path) {
    u16 from, to;
    s32 i;
    NavNode *region;
    NavLink *link;

    if (nav_graph == NULL) {
        path->next_point = path->destination;
        return 0;
    }
    from = nav_point_get_node(&path->position);
    to = nav_point_get_node(&path->destination);
    path->f30 = 0;
    if (nav_node_get_flags(from) & 1) {
        path->f30 = 2;
    }
    if (path->spline_index != -1) {
        { vu0_q **table = level_splines; path->next_point = table[nav_node_get_spline_index(from)][path->spline_index + 1]; }
    } else if (from == to) {
        path->next_point = path->destination;
    } else if (path->next_node == to) {
        path->next_point = path->destination;
    } else {
        vu0_q point;

        nav_node_get_position(path->next_node, &point);
        path->next_point = point;
    }
    if (nav_link_get_type(path->next_link) == 0x100) {
    region = &nav_graph->nodes[from];
    link = &nav_graph->links[region->first_link];
    for (i = 0; i < region->link_count; i++, link++) {
        if (link->target_node == path->next_node && link->link_id == path->next_link) {
            if (link->flags & 0x100) {
                path->f30 = 4;
            } else if (link->flags & 0x200) {
                    f32 t = spline_segment_crossing_fraction(path->position, path->next_point, nav_link_get_spline_index(path->next_link), 0);

                    if (0.0f <= t) {
                        vu0_q base = path->position;
                        vu0_q step = vu0_sub_xyz(path->next_point, base);

                        if (t * t * length2(step) < path->f44 * path->f44) {
                            path->f30 = 1;
                            step = vu0_scale_xyz(step, vu0_float_x(t));
                            path->next_point = vu0_add_xyz(step, path->position);
                            step = unit_of(step);
                            step = vu0_add_xyz(step, path->next_point);
                            path->next_point = step;
                        }
                    }
            }
            break;
        }
    }
    }
    return 0;
}
