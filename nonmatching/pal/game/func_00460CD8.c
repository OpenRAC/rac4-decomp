/* Not matching yet. SIZE ours 72 / disc 80.
 * Reproduce with
 * python tools/check_func.py --version pal func_00460CD8 nonmatching/pal/game/func_00460CD8.c --diff
 */
#include "common.h"

typedef void (*Callback)(void);

typedef struct {
    u32 key;
    Callback callbacks[3];
} Entry;

extern Entry D_003D7EF8[];
s32 D_0021EF98 = 24;

static inline Callback find_callback(u32 key, s32 lane)
{
    s32 i = 0;
    s32 count = D_0021EF98;
    Callback result = NULL;

    if (i < count) {
        const Entry *entry = D_003D7EF8;
        do {
            if (entry->key == key)
                result = entry->callbacks[lane];
            ++entry;
            ++i;
        } while (result == 0 && i < count);
    }
    return result;
}

typedef s32 (*ResultCallback_00460C38)(void);

typedef void (*ResultCallback_00460C88)(void);

typedef void (*ResultCallback_00460CD8)(void *);
ResultCallback_00460CD8 func_00460CD8(u32 key)
{
    return (void (*)(void *))find_callback(key, 2);
}
