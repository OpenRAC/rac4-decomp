/* Not matching yet: BYTES 240/916 (91 words differ) (tools/try_func.py func_0048E670 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"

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

extern s32 func_0048B688(Node *, vu0_q *, vu0_q *);
extern f32 func_0048B580(Node *, vu0_q *, vu0_q *);
extern Graph *D_00222550;

/* Finds the node of the graph nearest to the point, walking the open nodes
 * from the given one, and gives its distance. */
s32 func_0048E670(s32 id, vu0_q *point, f32 *out) {
    vu0_q distance[1];
    vu0_q local;
    vu0_q ones;
    Node *start;
    Node *node;
    Link *link;
    Link *end;
    f32 inside;
    f32 nearest;
    s32 index;
    s32 best;
    s32 gate;

    if (D_00222550 == 0 || (id & 0xFFFF) == 0xFFFF) {
        return 0xFFFF;
    }
    index = id & 0xFFFF;
    start = &D_00222550->nodes[index];
    node = start;
    inside = 1000000.0f;
    best = 0xFFFF;
    nearest = inside;
    link = D_00222550->links + start->first;
    end = link + start->count;
    link--;
    gate = 0;
    while (link < end) {
        if ((!((node->flags ^ 1) & 1)) && (gate == 0 || (!((D_00222550->gates[gate].flags ^ 1) & 1)))) {
            if (node->type == 5) {
                if (node != start) {
                    Link *child = D_00222550->links + node->first;
                    Link *last = child + node->count;

                    while (child < last) {
                        if (child->gate == 0 || (!((D_00222550->gates[child->gate].flags ^ 1) & 1))) {
                            Node *other = &D_00222550->nodes[link->node];

                            if (other->type != 5) {
                                if (func_0048B688(other, point, &local) != 0) {
                                    ones = vu0_ones();
                                    distance[0] = vu0_sum_xyz(vu0_square(vu0_sub_xyz(*point, node->centre)), ones);
                                    if (vu0_read_x(distance[0]) < nearest) {
                                        best = child->node;
                                        nearest = vec_x(distance[0]);
                                        inside = 0.0f;
                                    }
                                } else if (0.0f < inside) {
                                    f32 d = func_0048B580(other, point, &local);

                                    if (d < inside) {
                                        best = child->node;
                                        inside = d;
                                    }
                                }
                            }
                        }
                        child++;
                    }
                }
            } else if (func_0048B688(node, point, &local) != 0) {
                ones = vu0_ones();
                distance[0] = vu0_sum_xyz(vu0_square(vu0_sub_xyz(*point, node->centre)), ones);
                if (vu0_read_x(distance[0]) < nearest) {
                    best = index;
                    nearest = vec_x(distance[0]);
                    inside = 0.0f;
                }
            } else if (0.0f < inside) {
                f32 d = func_0048B580(node, point, &local);

                if (d < inside) {
                    best = index;
                    inside = d;
                }
            }
        }
        link++;
        index = link->node;
        node = &D_00222550->nodes[index];
        gate = link->gate;
    }
    if (out != 0) {
        *out = 0.0f < inside ? sqrt_asm(inside) : 0.0f;
    }
    return best & 0xFFFF;
}
