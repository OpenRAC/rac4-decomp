#include "common.h"
#include "names/pal/level_00.h"

typedef void (*Callback)(void);
typedef s32 (*ResultCallback)(void);

typedef struct {
    u32 key;
    Callback callbacks[3];
} Entry;

extern Entry iop_module_callbacks[];
s32 D_L00_0021E880 = 24;

/* Find the first matching callback in the selected column. */
static inline Callback find_callback(u32 key, s32 lane)
{
    const Entry *entry;
    Callback result = NULL;
    s32 i = 0;

    for (i = 0; !result && i < D_L00_0021E880; i++) {
        entry = &iop_module_callbacks[i];
        if (entry->key == key)
            result = entry->callbacks[lane];
    }
    return result;
}

ResultCallback func_L00_005CD9A8(u32 key)
{
    return (ResultCallback)find_callback(key, 0);
}

Callback func_L00_005CD9F8(u32 key)
{
    return find_callback(key, 1);
}
