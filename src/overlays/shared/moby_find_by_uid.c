#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad[0xB2];
    s16 uid;
    u8 padB4[0x100 - 0xB4];
} Moby;

extern Moby *moby_array;
extern Moby *moby_pool_end;

/* The first 0x100-byte record from `moby_array` up to `moby_pool_end` whose halfword at +0xB2 is id, or null. */
Moby *moby_find_by_uid(s32 unused, s32 id) {
    Moby *p;
    for (p = moby_array; p != moby_pool_end; p++) {
        if (p->uid == id) {
            return p;
        }
    }
    return 0;
}
