#include "common.h"

extern void func_L00_0076D2A8(void *arg0, s32 arg1);

typedef struct T1 {
    s32 f0;
    char *f4;
    char *f8;
    s32 fC;
} T1;

/* Resets every 0xD8-byte file request record, chains them into a free list and points the pool's
   free head at the first. */
void func_L00_0076CB98(T1 *pool) {
    s32 i;
    char *p;

    pool->fC = 0;
    for (i = 0; i < pool->f0; i++) {
        p = pool->f4 + i * 0xD8;
        func_L00_0076D2A8(p, i);
        *(s32 *)(p + 0xD4) = i * 0xD8 + (s32)pool->f4 + 0xD8;
    }
    *(s32 *)(pool->f4 + pool->f0 * 0xD8 - 4) = 0;
    pool->f8 = pool->f4;
}
