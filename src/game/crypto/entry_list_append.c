/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"

/* PAL donor: src/pal/game/crypto/entry_list_append.c at 62550176. */

typedef struct { s32 f0; s32 f4; } Pair;
typedef struct { char _p0[0xC]; s32 count; Pair *f10; } Type1;
extern s32 func_003FEB00(Type1 *, Pair **, s32);

// Grows the pair array by one slot and appends (a, value) when the growth succeeds.
s32 entry_list_append(Type1 *list, s32 key, s32 value) {
    Pair **entries = &list->f10;
    s32 result = func_003FEB00(list, entries, list->count * 8 + 8);
    if (result == 0) {
        (*entries)[list->count].f0 = key;
        (*entries)[list->count].f4 = value;
        list->count++;
    }
    return result;
}
