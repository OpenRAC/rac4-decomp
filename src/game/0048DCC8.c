#include "common.h"
#include "vu0.h"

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

extern Graph *D_002214D8;
extern void func_0048DEC0(Path *, vu0_q *);
extern s32 func_0048DEB0(void *, vu0_q *);
extern u16 func_0048EC60(void *);
extern void func_0048D228(s32, s32, s32, u16 *, u16 *, s32 *);
extern void func_0048D330(u16, u16, s32, u16 *, u16 *, s32 *);
extern void func_0048DA78(u16, u16, s32, u16 *, u16 *, s32 *);
extern s32 func_0048E3B0(Path *);

static inline s32 graphBusy(void)
{
    return D_002214D8->ready < D_002214D8->count || D_002214D8->pending > 0;
}

/* Select the local, group or region search and cache the next node. */
s32 func_0048DCC8(Path *path, vu0_q *start, vu0_q *end)
{
    u16 target, current;
    u8 busy;

    func_0048DEC0(path, start);
    func_0048DEB0(path, end);
    if (!D_002214D8) {
        path->position = path->end;
        path->node = 0xFFFF;
        path->next = 0xFFFF;
        return 0;
    }
    target = func_0048EC60(&path->end);
    current = func_0048EC60(&path->start);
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
        from = &D_002214D8->nodes[current];
        to = &D_002214D8->nodes[target];
        if (from->group == to->group) {
            func_0048D228(current, target, path->mask, &result.node, &result.next, &result.cost);
        } else {
            Group *source = &D_002214D8->groups[from->group];
            Group *dest = &D_002214D8->groups[to->group];

            if (source->region == dest->region)
                func_0048D330(current, target, path->mask, &result.node, &result.next, &result.cost);
            else
                func_0048DA78(current, target, path->mask, &result.node, &result.next, &result.cost);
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
    return func_0048E3B0(path);
}
