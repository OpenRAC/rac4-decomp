#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Node Node;
struct Node { char _p0[0x28]; Node *next; char _p1[0x90]; s16 o_class; };
extern s32 moby_active_list_head;

/* Walks the moby list from `moby_active_list_head` and returns the first moby of class 0x20ED, or 0. */
void *timed_kill_objective_find(void) {
    Node *moby = (Node *)moby_active_list_head;
    while (moby) {
        if (moby->o_class == 0x20ED) return moby;
        moby = moby->next;
    }
    return 0;
}
