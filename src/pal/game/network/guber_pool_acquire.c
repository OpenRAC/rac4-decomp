#include "common.h"
#include "pal/handle_pool.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

HandleEntry *guber_pool_acquire(u32 *handle, s32 activate)
{
    u32 pool = (*handle & object_id_type_mask) >> object_id_type_shift;
    HandleEntry **freeList = &guber_pool_free_lists.free[pool];
    HandleEntry **liveList = &guber_pool_free_lists.live[pool];
    HandleEntry *entry = *freeList;

    if (entry != NULL) {
        *freeList = entry->next;
        (*freeList)->previous = NULL;
        entry->previous = NULL;
        entry->next = *liveList;
        if (*liveList != NULL)
            (*liveList)->previous = entry;
        *liveList = entry;
        entry->handle = *handle;
        entry->methods->initialize(entry);
        if (activate != 0)
            entry->methods->activate(entry);
        return entry;
    }
    return NULL;
}
