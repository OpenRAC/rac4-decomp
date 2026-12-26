#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    vu0_q position, start, end;
    s32 unused, mask;
    u8 pad38[4];
    u16 next, node;
} Path;

typedef struct {
    u8 pad00[8];
    u16 group;
    u8 pad0A[0x16];
} Node;

typedef struct {
    u8 pad00[8];
    u16 region;
    u8 pad0A[2];
} Group;

typedef struct {
    u8 pad00[0x3010];
    Group *groups;
    s32 count;
    Node *nodes;
    u8 pad301C[0x3054 - 0x301C];
    s32 pending, ready;
} Graph;

extern Graph *nav_graph;
extern void nav_path_move_start(Path *, vu0_q *);
extern s32 nav_path_set_end(void *, vu0_q *);
extern u16 nav_point_get_node(void *);
extern void nav_graph_find_node_route(s32, s32, s32, u16 *, u16 *, s32 *);
extern void nav_graph_find_group_route(u16, u16, s32, u16 *, u16 *, s32 *);
extern void nav_graph_find_area_route(u16, u16, s32, u16 *, u16 *, s32 *);
extern s32 nav_path_pick_next_point(Path *);

static inline s32 graphBusy(void)
{
    return nav_graph->ready < nav_graph->count || nav_graph->pending > 0;
}

/* Select the local, group or region search and cache the next node. */
s32 nav_path_update(Path *path, vu0_q *start, vu0_q *end)
{
    u16 target, current;
    u8 busy;

    nav_path_move_start(path, start);
    nav_path_set_end(path, end);
    if (!nav_graph) {
        path->position = path->end;
        path->node = 0xFFFF;
        path->next = 0xFFFF;
        return 0;
    }
    target = nav_point_get_node(&path->end);
    current = nav_point_get_node(&path->start);
    busy = graphBusy();
    if (busy) {
        if (path->node == 0xFFFF) {
            path->node = current;
            path->next = 0;
        }
    } else if (current != target) {
        struct {
            u16 node, next;
            s32 cost;
        } result;
        Node *from, *to;

        result.node = 0xFFFF;
        result.next = 0xFFFF;
        result.cost = 0x7FFFFFFF;
        from = &nav_graph->nodes[current];
        to = &nav_graph->nodes[target];
        if (from->group == to->group) {
            nav_graph_find_node_route(current, target, path->mask, &result.node, &result.next, &result.cost);
        } else {
            Group *source = &nav_graph->groups[from->group];
            Group *dest = &nav_graph->groups[to->group];

            if (source->region == dest->region)
                nav_graph_find_group_route(current, target, path->mask, &result.node, &result.next, &result.cost);
            else
                nav_graph_find_area_route(current, target, path->mask, &result.node, &result.next, &result.cost);
        }
        if (result.node == 0xFFFF) {
            path->position = *start;
            path->next = 0xFFFF;
            path->node = 0xFFFF;
            return 2;
        }
        path->node = result.node;
        path->next = result.next;
    } else {
        path->node = target;
        path->next = 0;
    }
    return nav_path_pick_next_point(path);
}
