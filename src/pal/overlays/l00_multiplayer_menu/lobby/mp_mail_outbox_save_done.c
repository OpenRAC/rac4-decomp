#include "common.h"
#include "names/pal/levels.h"

typedef struct Type1 {
    char _p0[8];
    u32 f8;
} MenuRowList;

typedef struct {
    u8 pad00[0x14];
    s32 toggle;
    u8 pad18[4];
    s32 state;
    MenuRowList *rows;
    u32 result;
} MenuLongRowCommand;

typedef struct {
    u8 pad00[4];
    s32 state;
    MenuRowList *rows;
    u32 result;
} MenuShortRowCommand;

extern void *mp_mail_pool_get(MenuRowList *, u32);
extern void mp_mail_entry_end_save(s32 *);

/* Clear pending rows and toggle the command flag on the marking path. */
void mp_mail_outbox_save_done(s32 unused0, s32 unused1, s32 flag, MenuLongRowCommand *ctx)
{
    if (flag == 0) {
        u32 i = 0;
        s32 *rowFlags;

        if (ctx->rows->f8 != 0) {
            do {
                rowFlags = mp_mail_pool_get(ctx->rows, i);
                if (*rowFlags & 4) {
                    mp_mail_entry_end_save(rowFlags);
                }
                i += 1;
            } while (i < ctx->rows->f8);
        }
        ctx->state = 6;
    } else {
        u32 j = 0;
        s32 *rowFlags;

        if (j < ctx->rows->f8) {
            do {
                rowFlags = mp_mail_pool_get(ctx->rows, j);
                if (*rowFlags & 4) {
                    mp_mail_entry_end_save(rowFlags);
                    *rowFlags |= 2;
                }
                j += 1;
            } while (j < ctx->rows->f8);
        }
        ctx->state = 6;
        ctx->toggle ^= 1;
    }
    ctx->result = 0xFFFFFFFFU;
}

/* Clear pending rows and optionally mark them before completing the command. */
void mp_mail_inbox_save_done(s32 unused0, s32 unused1, s32 flag, MenuShortRowCommand *ctx)
{
    if (flag == 0) {
        u32 i = 0;
        s32 *rowFlags;

        if (ctx->rows->f8 != 0) {
            do {
                rowFlags = mp_mail_pool_get(ctx->rows, i);
                if (*rowFlags & 4) {
                    mp_mail_entry_end_save(rowFlags);
                }
                i += 1;
            } while (i < ctx->rows->f8);
        }
    } else {
        u32 j = 0;
        s32 *rowFlags;

        if (j < ctx->rows->f8) {
            do {
                rowFlags = mp_mail_pool_get(ctx->rows, j);
                if (*rowFlags & 4) {
                    mp_mail_entry_end_save(rowFlags);
                    *rowFlags |= 2;
                }
                j += 1;
            } while (j < ctx->rows->f8);
        }
    }
    ctx->state = 6;
    ctx->result = 0xFFFFFFFFU;
}
