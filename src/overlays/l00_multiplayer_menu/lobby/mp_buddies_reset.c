/* cflags: -O2 -G8 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xC];
    s32 base;
    u8 pad10[8];
    s32 count;
    s32 first;
} Pool;

typedef struct {
    s32 f0;
    s32 count;
    s32 *entries;
} List;

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    s32 fC;
    s32 f10;
    u8 f14;
    u8 pad15[7];
    u8 f1C;
    u8 pad1D[0xB];
    List lists[2];
    Pool *pool;
} Object;

extern u8 D_0021DF99[2];

static __inline__ List *list_at(Object *object, s32 i) {
    return (List *)(i * 12 + (s32)object + 0x28);
}

static __inline__ s32 entry_at(List *list, s32 j) {
    return list->entries[j];
}

/* Resets the object and gives the entries of its two lists back to the pool. */
void mp_buddies_reset(Object *buddies) {
    s32 i;
    s32 j;

    buddies->f4 = -1;
    buddies->f8 = 0;
    buddies->fC = -1;
    buddies->f10 = -1;
    buddies->f14 = 0;
    buddies->f1C = 0;
    if (buddies->pool != 0 && D_0021DF99[0] != 0) {
        for (i = 0; i < 2; i++) {
            s32 count = *(s32 *)(i * 12 + (s32)buddies + 0x2C);

            for (j = 0; j < count; j++) {
                s32 entry = entry_at((List *)((s32)buddies + 0x28) + i, j);
                    Pool *pool = buddies->pool;

                    *(s32 *)(entry + pool->base) = pool->first;
                    pool->first = entry;
                    pool->count++;
            }
        }
    }
    buddies->lists[0].count = 0;
    buddies->lists[1].count = 0;
}
