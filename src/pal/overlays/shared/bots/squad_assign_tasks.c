#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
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

extern Search squad_task_search_ntsc;
extern s32 game_frame_count;

extern void *func_0045D090(void *arg0);
extern s32 moby_list_find(const u8 *list, const void *item, s32 *out_index);
extern s32 spawn_link_release_order(void *arg0, void *arg1);
extern int moby_list_for_each(int *arg0, fn_0056D748 arg1, int arg2);
extern s32 spawn_link_set_order(void *arg0, u8 *arg1, void *arg2, f32 arg3);
extern void squad_task_rate_member();

/* Drops stale assignments from a chain of squad tasks, then for each task that needs one rates
   the members and gives it the best, keeping the current one unless the new score is over 1.5
   times higher. */
void squad_assign_tasks(u8 *owner, s32 arg, Node *node)
{
    Target *obj;

    for (; node != NULL; node = node->next) {
        if (node->active == 0) {
            continue;
        }
        if (node->target != NULL) {
            obj = func_0045D090(node->target);
            if (node->target == NULL || node->target->kind == 0xFE || node->target->kind == 0xFD
                || !moby_list_find(owner + 0xD0, node->target, NULL) || obj == NULL
                || obj->state == 2) {
                spawn_link_release_order(node, node->target);
            }
            if (node->target != NULL && ((game_frame_count - node->stamp) & 0xF) != 0) {
                continue;
            }
        }
        squad_task_search_ntsc.dist = 0.0f;
        squad_task_search_ntsc.owner = owner;
        squad_task_search_ntsc.node = node;
        squad_task_search_ntsc.found = NULL;
        squad_task_search_ntsc.arg = arg;
        if (!moby_list_for_each((int *)(owner + 0xD0), (fn_0056D748)squad_task_rate_member, (int)&squad_task_search_ntsc)) {
            continue;
        }
        if (squad_task_search_ntsc.found == NULL) {
            continue;
        }
        if (node->target != NULL) {
            if (squad_task_search_ntsc.dist <= node->range * 1.5f) {
                continue;
            }
            spawn_link_release_order(node, node->target);
        }
        obj = func_0045D090(squad_task_search_ntsc.found);
        if (obj != NULL && obj->f1C != 0) {
            spawn_link_release_order(obj->f4, squad_task_search_ntsc.found);
        }
        spawn_link_set_order(owner, (u8 *)node, squad_task_search_ntsc.found, squad_task_search_ntsc.dist);
    }
}
