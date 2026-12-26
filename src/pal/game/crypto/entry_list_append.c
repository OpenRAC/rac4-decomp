/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"

typedef struct { s32 key; s32 value; } Pair;
typedef struct { char _p0[0xC]; s32 count; Pair *entries; } PoolEntryList;
extern s32 pool_realloc(PoolEntryList *, Pair **, s32);

// Grows the pair array by one slot and appends (a, b) when the growth succeeds.
s32 entry_list_append(PoolEntryList *o, s32 a, s32 b) {
    Pair **p = &o->entries;
    s32 r = pool_realloc(o, p, o->count * 8 + 8);
    if (r == 0) {
        (*p)[o->count].key = a;
        (*p)[o->count].value = b;
        o->count++;
    }
    return r;
}
