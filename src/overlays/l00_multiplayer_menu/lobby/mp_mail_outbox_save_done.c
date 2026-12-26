#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[8];
    u32 entry_count;
} MpMailOutboxPool;

typedef struct {
    u8 pad0[0x14];
    s32 current_file_slot;
    u8 pad18[4];
    s32 state;
    MpMailOutboxPool *pool;
    u32 f24;
} MpMailOutboxSave;

extern void mp_mail_entry_end_save(s32 *arg0);
extern void *mp_mail_pool_get(MpMailOutboxPool *arg0, u32 arg1);

// Clear pending row flags, optionally mark the cleared rows, and finish the command.
void mp_mail_outbox_save_done(s32 unused0, s32 unused1, s32 flag, MpMailOutboxSave *ctx)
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
        ctx->state = 6;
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
        ctx->state = 6;
        ctx->current_file_slot ^= 1;
    }
    ctx->f24 = 0xFFFFFFFFU;
}
