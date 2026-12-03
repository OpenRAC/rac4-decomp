/* cflags: -G8 */
/* PAL SCES_532.85 near miss.
 * BYTES 11/80 in main and frontbin. Only the entry guard and count load differ.
 * The table setup and loop from +0x14 match in both copies after masking relocations.
 * A matching key with a null callback leaves the scan active.
 * Reproduce with python3 tools/check_func.py --version pal func_00460C88
 * nonmatching/pal/game/func_00460C88.c --diff.
 */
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
extern s32 D_0021EF98;

StartCallback func_00460C88(u32 key)
{
    s32 index = 0;
    StartCallback result = NULL;
    const CallbackEntry *entry;

    if (index < D_0021EF98) {
        entry = D_003D7EF8;
        do {
            if (entry->key == key) {
                result = entry->start;
            }
            ++entry;
            ++index;
        } while (result == NULL && index < D_0021EF98);
    }
    return result;
}
