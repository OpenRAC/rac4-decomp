#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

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

StartCallback func_00460C88(u32 key);

FinishCallback func_00460CD8(u32 key);
