/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_005102E8. */
typedef struct {
    s32 list;
    s32 f04;
    u32 depth;
    void **frames;
    u32 size;
    void *buffer;
} Asn1EncodeCtx;

extern void mem_set_checked(void *, s32, u32);
extern void lib_free(void *);
extern void item_list_destroy(Asn1EncodeCtx *);

/* Wipes and frees the encoder's buffer, frees every entry of its stack and the stack itself, and
   destroys the item list if there is one. */
void asn1_encode_ctx_free(Asn1EncodeCtx *ctx)
{
    u32 i;

    if (ctx->buffer != NULL) {
        mem_set_checked(ctx->buffer, 0, ctx->size);
        lib_free(ctx->buffer);
    }
    for (i = 0; i < ctx->depth; i++) {
        lib_free(ctx->frames[i]);
    }
    lib_free(ctx->frames);
    if (ctx->list != 0) {
        item_list_destroy(ctx);
    }
}
