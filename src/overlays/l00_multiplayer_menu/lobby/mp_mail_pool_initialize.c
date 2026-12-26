#include "common.h"
#include "names/levels.h"

// Set up the pool header (state 2, size, size capacity) and call `mp_mail_pool_reset`.

typedef struct MailPool {
    s32 f0;
    s32 f4;
    s32 capacity;
    s32 fC;
} MailPool;

extern void mp_mail_pool_reset(MailPool *arg0);

MailPool *mp_mail_pool_initialize(MailPool *pool, s32 size, s32 capacity) {
    pool->f0 = 2;
    pool->capacity = capacity;
    pool->fC = capacity;
    pool->f4 = size;
    mp_mail_pool_reset(pool);
    return pool;
}
