/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct Sink Sink;

typedef struct {
    s32 (*f0)(Sink *, void *, u32);
} SinkOperations;

struct Sink {
    SinkOperations *ops;
};

typedef struct {
    void *list;
    s32 pending;
    char _p8[4];
    s32 fC;
    u32 capacity;
    void *buffer;
    char _p18[4];
    Sink *sink;
} Asn1EncodeCtx;

extern s32 func_0040AA60(u32 *, s32 *, s32);
extern void func_00403308(void *, s32, u32);
extern void *lib_realloc(void *, u32);
extern void func_0040AC40(void *, u32 *, u32, s32 *, s32, s32);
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
    error = func_0040AA60(&size, &state, ctx->fC);
    if (error != 0) {
        return error;
    }
    if (ctx->capacity < size) {
        if (ctx->buffer != NULL) {
            func_00403308(ctx->buffer, 0, ctx->capacity);
        }
        data = lib_realloc(ctx->buffer, size);
        ctx->buffer = data;
        if (data == NULL) {
            return 0x803;
        }
        ctx->capacity = size;
    }
    func_0040AC40(ctx->buffer, &size, size, &state, ctx->fC, ctx->pending - 1);
    item_list_release_items(ctx->list, 1);
    ctx->pending = 0;
    return ctx->sink->ops->f0(ctx->sink, ctx->buffer, size);
}
