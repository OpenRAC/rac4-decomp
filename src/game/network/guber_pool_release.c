#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct GuberNode {
    u32 uid;
    struct GuberNode *next;
    struct GuberNode *prev;
} GuberNode;
extern u32 object_id_type_mask;
extern s32 object_id_type_shift;
extern GuberNode *guber_pool_free_lists[];
extern GuberNode *guber_pool_find_record(u32);

/* Remove a live entry and move it to the free list, returning its next entry. */
GuberNode *guber_pool_release(u32 *handle)
{
    u32 index = (*handle & object_id_type_mask) >> object_id_type_shift;
    GuberNode *p = guber_pool_find_record(*handle);
    GuberNode *result = 0;
    if (p) {
        GuberNode **free = &guber_pool_free_lists[index];
        GuberNode **live = (GuberNode **)((u32)guber_pool_free_lists - 0x1C + index * 4);
        GuberNode *previous = p->prev;
        GuberNode *next = p->next;
        if (previous)
            previous->next = next;
        if (p->next)
            p->next->prev = p->prev;
        if (*live == p)
            *live = p->next;
        p->prev = 0;
        p->next = *free;
        p->uid = 0xFFFFFFFFu;
        if (*free)
            (*free)->prev = p;
        *free = p;
        result = next;
    }
    return result;
}
