#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Node Node;
struct Node {
    s32 f0;
    u8 f4;
    u8 f5;
    u8 f6[2];
    s32 f8;
    u8 fC[0xC];
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 f28[0x10];
    Node *prev;
    Node *next;
    u8 f40[0x10];
};

extern Node shot_pool_previous_base[];
extern Node shot_pool[];
extern Node *free_shot_head;
extern Node *active_shot_head;

/* Link the node pool into a doubly linked list and reset the list heads. */
void shot_pool_reset(void) {
    s32 i;

    for (i = 0; i < 0x46; i++) {
        shot_pool[i].f0 = 0;
        shot_pool[i].f18 = 0;
        shot_pool[i].f20 = 0;
        shot_pool[i].f24 = 0;
        shot_pool[i].f1C = 0;
        shot_pool[i].f8 = 0;
        shot_pool[i].f5 = 0;
        if (i == 0) {
            shot_pool[i].prev = 0;
        } else {
            shot_pool[i].prev = &shot_pool_previous_base[i];
        }
        if (i == 0x45) {
            Node *last = &shot_pool[0x45];
            last->next = 0;
        } else {
            shot_pool[i].next = &shot_pool[i + 1];
        }
    }
    free_shot_head = shot_pool;
    active_shot_head = 0;
}
