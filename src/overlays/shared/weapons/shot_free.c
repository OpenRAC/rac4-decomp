#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct ShotListNode {
    s32 active;
    u8 pad4[4];
    s32 f8;
    u8 padC[0x10];
    s32 f1C;
    u8 pad20[0x18];
    struct ShotListNode *prev;
    struct ShotListNode *next;
} ShotListNode;

extern struct { ShotListNode *head; } free_shot_head;
extern ShotListNode *active_shot_head;

/* Removes a shot from the active list, puts it back at the front of the free list and returns
   the shot that followed it. */
ShotListNode *shot_free(ShotListNode *shot) {
    ShotListNode *n = shot;
    ShotListNode *next = n->next;

    if (n->active != 0) {
        n->active = 0;
    }
    n->f1C = 0;
    n->f8 = 0;
    if (n->prev != 0) {
        n->prev->next = n->next;
    }
    if (n->next != 0) {
        n->next->prev = n->prev;
    }
    if (active_shot_head == n) {
        active_shot_head = n->next;
    }
    free_shot_head.head->prev = n;
    n->next = free_shot_head.head;
    n->prev = 0;
    free_shot_head.head = n;
    return next;
}
