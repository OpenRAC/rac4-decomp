#include "common.h"
#include "pal/handle_pool.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

HandleEntry *guber_pool_release(u32 *handle)
{
    u32 index = (*handle & object_id_type_mask) >> object_id_type_shift;
    HandleEntry *p = guber_pool_find_record(*handle);
    HandleEntry *result = 0;
    if (p) {
        HandleEntry **free = &guber_pool_free_lists.free[index];
        HandleEntry **live = &guber_pool_free_lists.live[index];
        HandleEntry *previous = p->previous;
        HandleEntry *next = p->next;
        if (previous)
            previous->next = next;
        if (p->next)
            p->next->previous = p->previous;
        if (*live == p)
            *live = p->next;
        p->previous = 0;
        p->next = *free;
        p->handle = 0xFFFFFFFFu;
        if (*free)
            (*free)->previous = p;
        *free = p;
        result = next;
    }
    return result;
}
