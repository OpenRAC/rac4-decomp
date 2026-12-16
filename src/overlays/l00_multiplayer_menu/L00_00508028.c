/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004CC228 (L39); names from relocations vs retail. */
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

extern void *func_L00_004FACD8(s32);
extern void func_L00_004FAD28(void *);

S_004CC190 *func_L00_00508028(s32 cmp) {
    S_004CC190 *t;
    s32 i;

    t = func_L00_004FACD8(sizeof(S_004CC190));
    if (t == 0) {
        return 0;
    }
    t->items = func_L00_004FACD8(0x28 * 4);
    if (t->items != 0) {
        for (i = 0; i < 0x28; i++) {
            t->items[i] = 0;
        }
        t->cmp = cmp;
        t->capacity = 0x28;
        t->count = 0;
        t->sorted = 0;
        return t;
    }
    func_L00_004FAD28(t);
    return 0;
}
