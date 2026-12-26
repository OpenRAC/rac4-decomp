/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct Sink Sink;

typedef struct {
    s32 (*write)(Sink *, void *, u32);
} SinkOperations;

struct Sink {
    SinkOperations *ops;
};

typedef struct {
    void *list;
    s32 pending;
    char _p8[4];
    s32 entries;
    u32 capacity;
    void *buffer;
    char _p18[4];
    Sink *sink;
} Asn1EncodeCtx;

extern s32 ber_tokens_encoded_length(u32 *, s32 *, s32);
extern void mem_set_checked(void *, s32, u32);
extern void *lib_realloc(void *, u32);
extern void ber_tokens_encode_backwards(void *, u32 *, u32, s32 *, s32, s32);
extern void item_list_release_items(void *, s32);

/* Encodes the queued items backwards into the scratch buffer, growing it if needed, releases the
   list and writes the result to the sink. Returns 0, 0x803 when out of memory, or an error. */
s32 ber_flush_pending(Asn1EncodeCtx *ctx)
{
    u32 size;
    s32 state;
    s32 error;
    void *data;

    if (ctx->pending == 0) {
        return 0;
    }
    error = ber_tokens_encoded_length(&size, &state, ctx->entries);
    if (error != 0) {
        return error;
    }
    if (ctx->capacity < size) {
        if (ctx->buffer != NULL) {
            mem_set_checked(ctx->buffer, 0, ctx->capacity);
        }
        data = lib_realloc(ctx->buffer, size);
        ctx->buffer = data;
        if (data == NULL) {
            return 0x803;
        }
        ctx->capacity = size;
    }
    ber_tokens_encode_backwards(ctx->buffer, &size, size, &state, ctx->entries, ctx->pending - 1);
    item_list_release_items(ctx->list, 1);
    ctx->pending = 0;
    return ctx->sink->ops->write(ctx->sink, ctx->buffer, size);
}
