#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef s32 (*QueryCallback)(void);
typedef void (*StartCallback)(void);
typedef void (*FinishCallback)(void *);
typedef struct {
    u32 key;
    QueryCallback query;
    StartCallback start;
    FinishCallback finish;
} CallbackEntry;

extern CallbackEntry iop_module_callbacks[];
s32 iop_module_callback_count = 24;

/* Returns the query callback of the service table entry with the given key, or null. */
QueryCallback service_find_query(u32 key)
{
    const CallbackEntry *entry;
    QueryCallback result = NULL;
    s32 i = 0;

    for (i = 0; !result && i < iop_module_callback_count; i++) {
        entry = &iop_module_callbacks[i];
        if (entry->key == key)
            result = entry->query;
    }
    return result;
}

/* Returns the start callback of the service table entry with the given key, or null. */
StartCallback service_find_start(u32 key)
{
    const CallbackEntry *entry;
    StartCallback result = NULL;
    s32 i = 0;

    for (i = 0; !result && i < iop_module_callback_count; i++) {
        entry = &iop_module_callbacks[i];
        if (entry->key == key)
            result = entry->start;
    }
    return result;
}

/* Returns the finish callback registered for a module id in the callback table, or null when the
   id is not listed. */
FinishCallback iop_module_find_finish(u32 module_id)
{
    const CallbackEntry *entry;
    FinishCallback result = NULL;
    s32 i = 0;

    for (i = 0; !result && i < iop_module_callback_count; i++) {
        entry = &iop_module_callbacks[i];
        if (entry->key == module_id)
            result = entry->finish;
    }
    return result;
}
