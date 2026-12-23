/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

extern void func_004FAD28(void *);
extern void func_0011A518(void *, s32, s32);
typedef struct EvpMdCtxFreeView_0051A7B8 {
    s32 method;
    s32 f4;
    s32 len;
    void *buf;
} EvpMdCtxFreeView_0051A7B8;

/* Wipe the private digest buffer if allocated and free it and ctx. */
void func_L00_0051A7B8(EvpMdCtxFreeView_0051A7B8 *ctx) {
    if (ctx->buf != 0) {
        func_0011A518(ctx->buf, 0, ctx->len);
        func_004FAD28(ctx->buf);
    }
    func_004FAD28(ctx);
}
