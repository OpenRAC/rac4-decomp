/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct MailPool MailPool;
struct MailPool {
    char _p0[0x8];
    u32 capacity;
};

/* Returns the pool's entry at the index, or NULL when the index is out of range. */
void *mp_mail_pool_get(MailPool *pool, u32 index) {
    void *entry;

    entry = NULL;
    if (index < (u32) pool->capacity) {
        entry = (char *)pool + ((index * 0x24) + 0x10);
    }
    return entry;
}
