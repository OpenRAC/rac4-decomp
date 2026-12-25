#include "common.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x4];
    void *f4;
    u8 pad8[0x14];
    s32 f1C;
    u8 kind;
    u8 state;
} Target;

typedef struct Node {
    u8 pad0[0x8];
    s32 active;
    u8 padC[0x8];
    Target *target;
    f32 range;
    struct Node *next;
    u8 pad20[0x4];
    s32 stamp;
} Node;

typedef struct {
    f32 dist;
    Target *found;
    Node *node;
    u8 *owner;
    s32 arg;
} Search;

typedef void (*fn_0056D748)(int, int);

extern Search D_24AD00;
extern s32 game_frame_count;

extern void *func_0045D090(void *arg0);
extern s32 func_L01_0056D6F8(const u8 *list, const void *item, s32 *out_index);
extern s32 func_L01_0056E9D0(void *arg0, void *arg1);
extern int func_L01_0056D748(int *arg0, fn_0056D748 arg1, int arg2);
extern s32 func_L01_0056E8E0(void *arg0, u8 *arg1, void *arg2, f32 arg3);
extern void func_L01_0056EB20();

/* Drops stale assignments from a chain of squad tasks, then for each task that needs one rates
   the members and gives it the best, keeping the current one unless the new score is over 1.5
   times higher. */
void func_L01_0056CCB8(u8 *owner, s32 arg, Node *node)
{
    Target *obj;

    for (; node != NULL; node = node->next) {
        if (node->active == 0) {
            continue;
        }
        if (node->target != NULL) {
            obj = func_0045D090(node->target);
            if (node->target == NULL || node->target->kind == 0xFE || node->target->kind == 0xFD
                || !func_L01_0056D6F8(owner + 0xD0, node->target, NULL) || obj == NULL
                || obj->state == 2) {
                func_L01_0056E9D0(node, node->target);
            }
            if (node->target != NULL && ((game_frame_count - node->stamp) & 0xF) != 0) {
                continue;
            }
        }
        D_24AD00.dist = 0.0f;
        D_24AD00.owner = owner;
        D_24AD00.node = node;
        D_24AD00.found = NULL;
        D_24AD00.arg = arg;
        if (!func_L01_0056D748((int *)(owner + 0xD0), (fn_0056D748)func_L01_0056EB20, (int)&D_24AD00)) {
            continue;
        }
        if (D_24AD00.found == NULL) {
            continue;
        }
        if (node->target != NULL) {
            if (D_24AD00.dist <= node->range * 1.5f) {
                continue;
            }
            func_L01_0056E9D0(node, node->target);
        }
        obj = func_0045D090(D_24AD00.found);
        if (obj != NULL && obj->f1C != 0) {
            func_L01_0056E9D0(obj->f4, D_24AD00.found);
        }
        func_L01_0056E8E0(owner, (u8 *)node, D_24AD00.found, D_24AD00.dist);
    }
}
