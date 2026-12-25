#include "common.h"
#include "names/level_00.h"

typedef struct Node {
    s32 f0;
    u8 pad4[4];
    s32 f8;
    u8 padC[0x10];
    s32 f1C;
    u8 pad20[0x18];
    struct Node *prev;
    struct Node *next;
} Node;

extern struct { Node *head; } D_00223180;
extern Node *active_shot_head;

/* Removes a shot from the active list, puts it back at the front of the free list and returns
   the shot that followed it. */
Node *func_L00_006F69E0(Node *shot) {
    Node *n = shot;
    Node *next = n->next;

    if (n->f0 != 0) {
        n->f0 = 0;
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
    D_00223180.head->prev = n;
    n->next = D_00223180.head;
    n->prev = 0;
    D_00223180.head = n;
    return next;
}
