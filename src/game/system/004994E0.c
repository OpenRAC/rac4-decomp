/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
};

s32 func_004993D0(s32);
s32 func_004A2D90(s32, s32, s32);

/* Drops a reference to a cache entry and, at zero, resets its object and frees its buffer. */
void func_004994E0(Type1 *entry) {
    s32 references;

    references = entry->f8 - 1;
    entry->f8 = references;
    if (references == 0) {
        func_004A2D90(entry->f4, 0, 0);
        entry->f10 = 0;
        entry->fC = 0;
        func_004993D0(entry->f0);
        entry->f0 = 0;
    }
}
