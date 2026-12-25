#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[4];
    u16 f4;
    s16 f6;
    u16 f8;
    u8 padA[0x16];
} Type1;

typedef struct {
    u8 pad0[8];
    u16 f8;
    u8 padA[2];
} Type2;

typedef struct {
    u8 pad0[4];
    u16 f4;
    s16 f6;
    u16 f8;
    u8 padA[2];
} Type3;

typedef struct {
    u16 f0;
    u16 f2;
} Type4;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
} Type5;

typedef struct {
    u8 pad0[0x3010];
    Type2 *f3010;
    s32 f3014;
    Type1 *f3018;
    s32 f301C;
    Type5 *f3020;
    u8 pad3024[0xC];
    Type3 *f3030;
    s32 f3034;
    Type4 *f3038;
} Type6;

extern Type6 *nav_graph;

void nav_graph_find_node_route(u16 arg0, u16 arg1, s32 arg2, u16 *arg3, u16 *arg4, s32 *arg5);
void nav_graph_find_group_route(u16 arg0, u16 arg1, s32 arg2, u16 *arg3, u16 *arg4, s32 *arg5);

/* Searches recursively through area exits for the cheapest route from one node to another,
   marking each area on the way so that it is not entered twice. Writes the next node, gate and
   cost. */
void nav_graph_search_areas(u16 from_node, u16 to_node, s32 mask, u16 *next_node, u16 *next_gate, s32 *cost) {
    u16 a0;
    u16 a1;
    u16 b0;
    u16 b1;
    u16 c0;
    u16 c1;
    s32 aCost;
    s32 bCost;
    s32 cCost;
    Type1 *n0;
    Type1 *n1;
    Type2 *e0;
    Type2 *e1;
    Type3 *area;
    Type4 *it;
    Type4 *end;
    Type1 *node;
    Type5 *e;
    Type5 *eend;
    s32 sum;

    *next_node = 0xFFFF;
    *next_gate = 0xFFFF;
    *cost = 0xFFFFFF;
    n0 = &nav_graph->f3018[from_node];
    n1 = &nav_graph->f3018[to_node];
    e0 = &nav_graph->f3010[n0->f8];
    e1 = &nav_graph->f3010[n1->f8];
    area = &nav_graph->f3030[e0->f8];
    if (((u16 *)area)[4] & 0x1000) {
        return;
    }
    ((u16 *)area)[4] |= 0x1000;
    if (from_node == to_node) {
        *next_node = from_node;
        *next_gate = 0;
        *cost = 0;
    } else if (e0->f8 == e1->f8) {
        if (n0->f8 == n1->f8) {
            nav_graph_find_node_route(from_node, to_node, mask, &a0, &a1, &aCost);
        } else {
            nav_graph_find_group_route(from_node, to_node, mask, &a0, &a1, &aCost);
        }
        if (a0 != 0xFFFF && aCost < *cost) {
            *next_node = a0;
            *next_gate = a1;
            *cost = aCost;
        }
    } else {
        it = &nav_graph->f3038[area->f4];
        end = it + area->f6;
        for (; it != end; it++) {
            nav_graph_search_areas(it->f2, to_node, mask, &b0, &b1, &bCost);
            if (b0 == 0xFFFF) {
                continue;
            }
            node = &nav_graph->f3018[it->f0];
            if (from_node == it->f0) {
                e = &nav_graph->f3020[node->f4];
                eend = e + node->f6;
                for (; e != eend; e++) {
                    if (((u16 *)e)[0] == it->f2) {
                        c0 = ((u16 *)e)[0];
                        c1 = ((u16 *)e)[1];
                        cCost = ((u16 *)e)[2];
                        break;
                    }
                }
                if (e == eend) {
                    c0 = -1;
                }
            } else if (n0->f8 == node->f8) {
                nav_graph_find_node_route(from_node, it->f0, mask, &c0, &c1, &cCost);
            } else {
                nav_graph_find_group_route(from_node, it->f0, mask, &c0, &c1, &cCost);
            }
            if (c0 != 0xFFFF) {
                sum = bCost + cCost;
                if (sum > 0xFFFF) {
                    sum = 0xFFFF;
                }
                if (sum < *cost) {
                    *next_node = c0;
                    *next_gate = c1;
                    *cost = sum;
                }
            }
        }
    }
    ((u16 *)area)[4] &= 0xEFFF;
}
