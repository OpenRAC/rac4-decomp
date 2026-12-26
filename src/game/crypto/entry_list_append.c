/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"

/* PAL donor: src/pal/game/crypto/entry_list_append.c at 62550176. */

typedef struct { s32 key; s32 value; } Pair;
typedef struct { char _p0[0xC]; s32 count; Pair *entries; } PoolEntryList;
extern s32 pool_realloc(PoolEntryList *, Pair **, s32);

// Grows the pair array by one slot and appends (a, value) when the growth succeeds.
s32 entry_list_append(PoolEntryList *list, s32 key, s32 value) {
    Pair **entries = &list->entries;
    s32 result = pool_realloc(list, entries, list->count * 8 + 8);
    if (result == 0) {
        (*entries)[list->count].key = key;
        (*entries)[list->count].value = value;
        list->count++;
    }
    return result;
}
