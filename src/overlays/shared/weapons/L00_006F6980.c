#include "common.h"
#include "names/level_00.h"

typedef struct Node {
    u8 pad[0x38];
    struct Node *prev;
    struct Node *next;
} Node;

extern struct { Node *a; Node *b; } D_00223180;
extern Node *active_shot_head;

/* Moves the first node of the free shot list to the front of the active list and returns it.
   Returns 0 when only one node or none is left. */
Node *func_L00_006F6980(void) {
    Node *shot = D_00223180.a;
    Node *next;

    if (shot != 0) {
        next = shot->next;
        if (next != 0) {
            D_00223180.a = next;
            next->prev = 0;
            shot->prev = 0;
            shot->next = D_00223180.b;
            if (D_00223180.b != 0) {
                D_00223180.b->prev = shot;
            }
            active_shot_head = shot;
            return shot;
        }
    }
    return 0;
}
