#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[4];
    u16 first_link;
    s16 link_count;
    u16 group;
    u8 padA[0x16];
} NavNode;

typedef struct {
    u8 pad0[8];
    u16 area;
    u8 padA[2];
} NavGroup;

typedef struct {
    u8 pad0[4];
    u16 first_exit;
    s16 exit_count;
    u16 f8;
    u8 padA[2];
} NavArea;

typedef struct {
    u16 from_node;
    u16 to_node;
} NavAreaExit;

typedef struct {
    u16 target_node;
    u16 f2;
    u16 f4;
    u16 f6;
} NavLink;

typedef struct {
    u8 pad0[0x3010];
    NavGroup *groups;
    s32 f3014;
    NavNode *nodes;
    s32 f301C;
    NavLink *links;
    u8 pad3024[0xC];
    NavArea *areas;
    s32 f3034;
    NavAreaExit *area_exits;
} NavGraph;

extern NavGraph *nav_graph;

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
    NavNode *n0;
    NavNode *n1;
    NavGroup *e0;
    NavGroup *e1;
    NavArea *area;
    NavAreaExit *it;
    NavAreaExit *end;
    NavNode *node;
    NavLink *e;
    NavLink *eend;
    s32 sum;

    *next_node = 0xFFFF;
    *next_gate = 0xFFFF;
    *cost = 0xFFFFFF;
    n0 = &nav_graph->nodes[from_node];
    n1 = &nav_graph->nodes[to_node];
    e0 = &nav_graph->groups[n0->group];
    e1 = &nav_graph->groups[n1->group];
    area = &nav_graph->areas[e0->area];
    if (((u16 *)area)[4] & 0x1000) {
        return;
    }
    ((u16 *)area)[4] |= 0x1000;
    if (from_node == to_node) {
        *next_node = from_node;
        *next_gate = 0;
        *cost = 0;
    } else if (e0->area == e1->area) {
        if (n0->group == n1->group) {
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
        it = &nav_graph->area_exits[area->first_exit];
        end = it + area->exit_count;
        for (; it != end; it++) {
            nav_graph_search_areas(it->to_node, to_node, mask, &b0, &b1, &bCost);
            if (b0 == 0xFFFF) {
                continue;
            }
            node = &nav_graph->nodes[it->from_node];
            if (from_node == it->from_node) {
                e = &nav_graph->links[node->first_link];
                eend = e + node->link_count;
                for (; e != eend; e++) {
                    if (((u16 *)e)[0] == it->to_node) {
                        c0 = ((u16 *)e)[0];
                        c1 = ((u16 *)e)[1];
                        cCost = ((u16 *)e)[2];
                        break;
                    }
                }
                if (e == eend) {
                    c0 = -1;
                }
            } else if (n0->group == node->group) {
                nav_graph_find_node_route(from_node, it->from_node, mask, &c0, &c1, &cCost);
            } else {
                nav_graph_find_group_route(from_node, it->from_node, mask, &c0, &c1, &cCost);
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
