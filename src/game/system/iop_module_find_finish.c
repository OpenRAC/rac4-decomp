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

StartCallback func_00460C88(u32 key);

/* Returns the finish callback registered for a module id in the callback table, or null when the
   id is not listed. */
FinishCallback iop_module_find_finish(u32 module_id)
{
    const CallbackEntry *entry;
    FinishCallback finish = NULL;
    s32 i = 0;

    for (i = 0; !finish && i < iop_module_callback_count; i++) {
        entry = &iop_module_callbacks[i];
        if (entry->key == module_id)
            finish = entry->finish;
    }
    return finish;
}
