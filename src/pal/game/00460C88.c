#include "common.h"

typedef s32 (*QueryCallback)(void);
typedef void (*StartCallback)(void);
typedef void (*FinishCallback)(void *);
typedef struct {
    u32 key;
    QueryCallback query;
    StartCallback start;
    FinishCallback finish;
} CallbackEntry;

extern CallbackEntry D_003D7EF8[];
s32 D_0021EF98 = 24;

QueryCallback func_00460C38(u32 key)
{
    const CallbackEntry *entry;
    QueryCallback result = NULL;
    s32 i = 0;

    for (i = 0; !result && i < D_0021EF98; i++) {
        entry = &D_003D7EF8[i];
        if (entry->key == key)
            result = entry->query;
    }
    return result;
}

StartCallback func_00460C88(u32 key)
{
    const CallbackEntry *entry;
    StartCallback result = NULL;
    s32 i = 0;

    for (i = 0; !result && i < D_0021EF98; i++) {
        entry = &D_003D7EF8[i];
        if (entry->key == key)
            result = entry->start;
    }
    return result;
}

FinishCallback func_00460CD8(u32 key)
{
    const CallbackEntry *entry;
    FinishCallback result = NULL;
    s32 i = 0;

    for (i = 0; !result && i < D_0021EF98; i++) {
        entry = &D_003D7EF8[i];
        if (entry->key == key)
            result = entry->finish;
    }
    return result;
}
