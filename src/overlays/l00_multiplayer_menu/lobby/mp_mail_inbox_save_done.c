#include "common.h"
#include "names/levels.h"

typedef struct MpMailInboxPool MpMailInboxPool;
extern void mp_mail_entry_end_save(s32 *arg0);
extern void *mp_mail_pool_get(MpMailInboxPool *arg0, u32 arg1);

struct MpMailInboxPool {
    char _p0[8];
    u32 entry_count;
};

typedef struct MpMailInboxSave {
    u8 _p0[4];
    s32 state;
    MpMailInboxPool *pool;
    u32 fC;
} MpMailInboxSave;

/* Clears flagged entries, optionally marks them, and records command completion. */
void mp_mail_inbox_save_done(s32 unused0, s32 unused1, s32 flag, MpMailInboxSave *ctx)
{
    if (flag == 0) {
        u32 i = 0;
        s32 *rowFlags;

        if (ctx->pool->entry_count != 0) {
            do {
                rowFlags = mp_mail_pool_get(ctx->pool, i);
                if (*rowFlags & 4) {
                    mp_mail_entry_end_save(rowFlags);
                }
                i += 1;
            } while (i < ctx->pool->entry_count);
        }
    } else {
        u32 j = 0;
        s32 *rowFlags;

        if (j < ctx->pool->entry_count) {
            do {
                rowFlags = mp_mail_pool_get(ctx->pool, j);
                if (*rowFlags & 4) {
                    mp_mail_entry_end_save(rowFlags);
                    *rowFlags |= 2;
                }
                j += 1;
            } while (j < ctx->pool->entry_count);
        }
    }
    ctx->state = 6;
    ctx->fC = 0xFFFFFFFFU;
}
