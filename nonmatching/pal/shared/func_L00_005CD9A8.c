/* Not matching yet. BYTES 26/80 (9 words differ).
 * Differing instruction offsets include 0x0, 0x4, 0x8, 0xC and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_005CD9A8 nonmatching/pal/shared/func_L00_005CD9A8.c --diff
 */
#include "common.h"

typedef void (*Callback)(void);

typedef struct {
    u32 key;
    Callback callbacks[3];
} Entry;

extern Entry D_L00_004C9088[];
s32 D_L00_0021E880 = 24;

static inline Callback find_callback(u32 key, s32 lane)
{
    const Entry *entry;
    s32 count = D_L00_0021E880;
    Callback result = NULL;
    s32 i = 0;

    if (i >= count)
        return result;

    entry = D_L00_004C9088;
    do {
        if (entry->key == key)
            result = entry->callbacks[lane];
        ++entry;
        if (result != NULL)
            break;
    } while (++i < count);
    return result;
}
typedef s32 (*ResultCallback_005CD9A8)(void);
ResultCallback_005CD9A8 func_L00_005CD9A8(u32 key)
{
    return (s32 (*)(void))find_callback(key, 0);
}

typedef void (*ResultCallback_005CD9F8)(void);
