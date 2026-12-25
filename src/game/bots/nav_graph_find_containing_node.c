/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u16 type;
    u8 flags;
    u8 pad3;
    u16 first;
    s16 count;
    u8 pad8[0x8];
    vu0_q centre;
} Node;

typedef struct {
    u16 node;
    u16 gate;
    u8 pad4[0x4];
} Link;

typedef struct {
    u8 pad0[0x2];
    u8 flags;
    u8 pad3[0x5];
} Gate;

typedef struct {
    u8 pad0[0x3018];
    Node *nodes;
    u8 pad301C[0x4];
    Link *links;
    u8 pad3024[0x4];
    Gate *gates;
} Graph;

extern Graph *nav_graph;
extern s32 shape_contains_point(Node *, vu0_q *, vu0_q *);
extern f32 shape_scaled_distance_squared(Node *, vu0_q *, vu0_q *);

static __inline__ void subtract(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

/* Finds the node that holds the point, or else the closest one, among the given node, its neighbours and the
 * nodes behind neighbours of type 5, through open gates only; gives its distance too. 0xFFFF for none. */
u16 nav_graph_find_containing_node(u16 node_id, vu0_q *point, f32 *out) {
    vu0_q distance[1];
    vu0_q local;
    vu0_q ones, away, centre, squares;
    s32 acc;
    Node *start;
    Node *node;
    Link *link;
    Link *end;
    f32 inside;
    f32 nearest;
    s32 index;
    s32 first;
    s32 best;
    s32 gate;

    first = node_id & 0xFFFF;
    if (nav_graph == 0 || first == 0xFFFF) {
        return 0xFFFF;
    }
    node = &nav_graph->nodes[first];
    index = first;
    start = node;
    inside = 1000000.0f;
    best = 0xFFFF;
    nearest = inside;
    link = nav_graph->links + start->first;
    end = link + start->count;
    link--;
    gate = 0;
    while (link < end) {
        if (!((node->flags ^ 1) & 1) && (gate == 0 || !((nav_graph->gates[gate].flags ^ 1) & 1))) {
            if (node->type == 5) {
                if (node != start) {
                    Link *child = nav_graph->links + node->first;
                    Link *last = child + node->count;

                    while (child < last) {
                        if (child->gate == 0 || !((nav_graph->gates[child->gate].flags ^ 1) & 1)) {
                            Node *other = &nav_graph->nodes[link->node];

                            if (other->type != 5) {
                                if (shape_contains_point(other, point, &local) != 0) {
                                    ones = vu0_ones();
                                    centre = node->centre;
                                    subtract(&away, point, &centre);
                                    squares = vu0_mul(away, away);
                                    vu0_sum_onto(away, squares, ones, acc);
                                    distance[0] = away;
                                    if (vu0_read_x(distance[0]) < nearest) {
                                        best = child->node;
                                        nearest = vu0_read_x_again(distance[0]);
                                        inside = 0.0f;
                                    }
                                } else if (0.0f < inside) {
                                    f32 far = shape_scaled_distance_squared(other, point, &local);

                                    if (far < inside) {
                                        best = child->node;
                                        inside = far;
                                    }
                                }
                            }
                        }
                        child++;
                    }
                }
            } else if (shape_contains_point(node, point, &local) != 0) {
                ones = vu0_ones();
                centre = node->centre;
                subtract(&away, point, &centre);
                squares = vu0_mul(away, away);
                vu0_sum_onto(away, squares, ones, acc);
                distance[0] = away;
                if (vu0_read_x(distance[0]) < nearest) {
                    best = index;
                    inside = 0.0f;
                    nearest = vu0_read_x_again(distance[0]);
                }
            } else if (0.0f < inside) {
                f32 far = shape_scaled_distance_squared(node, point, &local);

                if (far < inside) {
                    best = index;
                    inside = far;
                }
            }
        }
        link++;
        index = link->node;
        node = &nav_graph->nodes[index];
        gate = link->gate;
    }
    if (out != 0) {
        *out = 0.0f < inside ? sqrt_asm(inside) : 0.0f;
    }
    return best;
}
