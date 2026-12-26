#include "common.h"
#include "names/levels.h"

extern void net_file_request_reset(void *arg0, s32 arg1);

typedef struct T1 {
    s32 count;
    char *records;
    char *free_head;
    s32 fC;
} T1;

/* Resets every 0xD8-byte file request record, chains them into a free list and points the pool's
   free head at the first. */
void net_file_pool_init(T1 *pool) {
    s32 i;
    char *p;

    pool->fC = 0;
    for (i = 0; i < pool->count; i++) {
        p = pool->records + i * 0xD8;
        net_file_request_reset(p, i);
        *(s32 *)(p + 0xD4) = i * 0xD8 + (s32)pool->records + 0xD8;
    }
    *(s32 *)(pool->records + pool->count * 0xD8 - 4) = 0;
    pool->free_head = pool->records;
}
