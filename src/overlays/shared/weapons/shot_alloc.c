#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Node {
    u8 pad[0x38];
    struct Node *prev;
    struct Node *next;
} Node;

extern struct { Node *a; Node *b; } free_shot_head;
extern Node *active_shot_head;

/* Moves the first node of the free shot list to the front of the active list and returns it.
   Returns 0 when only one node or none is left. */
Node *shot_alloc(void) {
    Node *shot = free_shot_head.a;
    Node *next;

    if (shot != 0) {
        next = shot->next;
        if (next != 0) {
            free_shot_head.a = next;
            next->prev = 0;
            shot->prev = 0;
            shot->next = free_shot_head.b;
            if (free_shot_head.b != 0) {
                free_shot_head.b->prev = shot;
            }
            active_shot_head = shot;
            return shot;
        }
    }
    return 0;
}
