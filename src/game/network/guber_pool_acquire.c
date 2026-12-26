#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type2 {
    s32 f0;
    s32 f4;
    void (*f8)(void *);
    void (*fC)(void *);
} Type2;

typedef struct GuberNode {
    u32 uid;
    struct GuberNode *next;
    struct GuberNode *prev;
    Type2 *guber_class;
} GuberNode;

extern s32 object_id_type_shift;
extern s32 object_id_type_mask;
extern GuberNode *guber_pool_free_lists[];

/* Pops a node from the indexed free list, links it into the active list, and initializes it. */
GuberNode *guber_pool_acquire(u32 *arg0, s32 arg1) {
    u32 idx = (*arg0 & object_id_type_mask) >> object_id_type_shift;
    GuberNode **freeSlot = &guber_pool_free_lists[idx];
    GuberNode **activeSlot = &(guber_pool_free_lists - 7)[idx];
    GuberNode *node = *freeSlot;

    if (node != 0) {
        GuberNode *next = node->next;
        *freeSlot = next;
        next->prev = 0;
        node->prev = 0;
        node->next = *activeSlot;
        if (*activeSlot != 0) {
            (*activeSlot)->prev = node;
        }
        *activeSlot = node;
        node->uid = *arg0;
        node->guber_class->fC(node);
        if (arg1 != 0) {
            node->guber_class->f8(node);
        }
        return node;
    }
    return 0;
}
