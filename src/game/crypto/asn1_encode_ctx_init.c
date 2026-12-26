/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { s32 f0; char f4[0x18]; s32 sink; } Asn1EncodeCtx;
extern void *mem_set_checked(void *, s32, u32);
s32 item_list_create(Asn1EncodeCtx *);
/* Clears an encoder context after its first word, creates its item list and, if that works,
   stores the output sink. */
s32 asn1_encode_ctx_init(Asn1EncodeCtx *ctx, s32 sink) {
    s32 status;

    mem_set_checked(ctx->f4, 0, 0x18);
    status = item_list_create(ctx);
    if (status == 0) {
        ctx->sink = sink;
    }
    return status;
}
