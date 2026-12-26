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

QueryCallback func_00460C38(u32 key);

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

FinishCallback func_00460CD8(u32 key);
