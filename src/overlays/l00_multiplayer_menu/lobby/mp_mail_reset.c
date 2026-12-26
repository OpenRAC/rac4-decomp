#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 f0;
    s32 inbox_state;
    void *inbox_pool;
    u32 fC;
    s32 f10[3];
    s32 outbox_state;
    void *outbox_pool;
    u32 f24;
} MpMailbox;

extern void mp_mail_pool_reset(void *arg0);

/* resets an object: invalidates ids, releases two sub-objects, clears fields */
void mp_mail_reset(MpMailbox *arg0) {
    arg0->fC = 0xFFFFFFFF;
    arg0->f24 = 0xFFFFFFFF;
    mp_mail_pool_reset(arg0->inbox_pool);
    mp_mail_pool_reset(arg0->outbox_pool);
    arg0->outbox_state = 0;
    arg0->inbox_state = 0;
    arg0->f0 = 0;
}
