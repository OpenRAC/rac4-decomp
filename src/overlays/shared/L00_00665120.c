#include "common.h"
#include "names/level_00.h"

typedef struct {
    u8 pad[0xB2];
    s16 fB2;
    u8 padB4[0x100 - 0xB4];
} Type1;

extern Type1 *moby_array;
extern Type1 *moby_pool_end;

/* The first 0x100-byte record from `moby_array` up to `moby_pool_end` whose halfword at +0xB2 is id, or null. */
Type1 *func_L00_00665120(s32 unused, s32 id) {
    Type1 *p;
    for (p = moby_array; p != moby_pool_end; p++) {
        if (p->fB2 == id) {
            return p;
        }
    }
    return 0;
}
