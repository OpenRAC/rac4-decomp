/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0xC];
    void *(*alloc)(void *, s32, u32);
} Type2;

typedef struct {
    u8 pad0[0x10414];
    s32 allocation_count;
    u8 pad10418[0x4];
    Type2 *vtable;
} WebHeap;

extern void assert_fail(char *arg0, s32 arg1);
extern char str_cmemory_context_base_cpp[];

/* Allocates size bytes plus padding through the allocator at ctx->f1041C (line and file are unused). */
void *heap_alloc(WebHeap *ctx, s32 size, u32 align, s32 line, char *file) {
    u32 n = 4;
    void *p;

    if (align >= 0x100) {
        assert_fail(str_cmemory_context_base_cpp, 0x52);
    }
    if (align != 0) {
        if (align > 4) {
            n = align;
        }
    }
    p = ctx->vtable->alloc(ctx, size + n * 2, align);
    ctx->allocation_count++;
    return p;
}
