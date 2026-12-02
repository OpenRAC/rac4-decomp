/* cflags: @ee29 -O2 -G0 */
/* SIZE ours 172 / disc 184. Searches descriptor keys and returns three fields. Loop entry and the clearing stores differ.
 * Reproduce with tools/check_func.py --version pal func_L00_0055CF98.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_0055CF98
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0055CF98.c --diff. */
#include "common.h"

typedef struct {
    u32 key;
    s32 offset;
} PalRuntimeEntry;

typedef struct {
    s32 count;
    PalRuntimeEntry entries[1];
} PalRuntimeEntryTable;

typedef struct {
    s32 origin;
    s32 count;
    const void *payload;
} PalRuntimeEntryInfo;

extern PalRuntimeEntryTable D_L00_00565790;
extern void func_L00_005656B8(u32, u32, u32, u32, s32, const void *);
extern void func_L00_0055D050(u32, u32, u32, u32, s32, const void *);
extern void func_00126E20(s32);

void func_L00_0055CF98(u32 key, s32 *origin, s32 *count, const void **payload)
{
    PalRuntimeEntryTable *table;
    s32 i;
    s32 offset = -1;
    if (key != 0) {
        table = &D_L00_00565790;
        for (i = 0; i < table->count; ++i) {
            if (table->entries[i].key >> 1 == key) {
                offset = table->entries[i].offset;
                break;
            }
        }
        if (offset >= 0) {
            s32 *entry = (s32 *)((u8 *)&table->entries[table->count] + offset);
            *origin = entry[0];
            *count = entry[1];
            *payload = &entry[2];
            return;
        }
    }
    *origin = 0;
    *count = 0;
    *payload = NULL;
}
