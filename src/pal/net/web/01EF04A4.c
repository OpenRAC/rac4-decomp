/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

typedef struct {
    u8 pad0[0xC];
    void *(*alloc)(void *, s32, u32);
} Type2;

typedef struct {
    u8 pad0[0x10414];
    s32 f10414;
    u8 pad10418[0x4];
    Type2 *f1041C;
} Type1;

extern void assert_fail(char *arg0, s32 arg1);
extern char D_0019C5C0[];

/* Allocates size bytes plus padding through the allocator at ctx->f1041C (line and file are unused). */
void *func_01EF04A4(Type1 *ctx, s32 size, u32 align, s32 line, char *file) {
    u32 n = 4;
    void *p;

    if (align >= 0x100) {
        assert_fail(D_0019C5C0, 0x52);
    }
    if (align != 0) {
        if (align > 4) {
            n = align;
        }
    }
    p = ctx->f1041C->alloc(ctx, size + n * 2, align);
    ctx->f10414++;
    return p;
}
