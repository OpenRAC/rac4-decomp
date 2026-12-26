/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Entry;

typedef struct {
    s32 f0;
    s32 f4;
    Entry *f8;
} Type1;

// Returns the first entry of the table whose key (word 0) equals key, or 0 (also for key 0).
s32 *pool_find_record(s32 owner, s32 key) {
    Type1 *o = (Type1 *)owner;
    s32 n;
    s32 t;
    Entry *e;

    if (key == 0) {
        return 0;
    }
    n = o->f0;
    e = o->f8;
    for (; t = n, n--, t != 0; e++) {
        if (e->f0 == key) {
            return &e->f0;
        }
    }
    return 0;
}
