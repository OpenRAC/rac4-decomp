/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004CC190 (L39); names from relocations vs retail. */
#include "common.h"


typedef struct S_004CC178 {
    s32 count;
    s32 *items;
    s32 sorted;
    s32 capacity;
    s32 cmp;
} S_004CC178;

typedef struct S_004CC190 {
    s32 count;
    s32 *items;
    s32 sorted;
    s32 capacity;
    s32 cmp;
} S_004CC190;

extern S_004CC190 *func_L00_00508028(s32);
extern void *func_L00_004FAD00(void *, s32, s32);
extern void *func_0011A370(void *, void *, s32);

S_004CC190 *func_L00_00507F90(S_004CC190 *src) {
    S_004CC190 *t;
    s32 *p;

    t = func_L00_00508028(src->cmp);
    if (t != 0) {
        p = func_L00_004FAD00(t->items, src->capacity * 4, 0);
        if (p != 0) {
            t->items = p;
            t->count = src->count;
            func_0011A370(p, src->items, src->count * 4);
            t->sorted = src->sorted;
            t->capacity = src->capacity;
            t->cmp = src->cmp;
            return t;
        }
    }
    return 0;
}
