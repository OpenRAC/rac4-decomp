/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 str_chttp_cpp[];
extern s32 heap_alloc(s32, s32, s32, s32, s32, s32, s32, s32);

/* Allocates `size` bytes, 4-byte aligned, from heap `heap` for the HTTP code. */
s32 http_heap_alloc(s32 size, s32 heap, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return heap_alloc(heap, size, 4, 0x32, (s32)str_chttp_cpp, arg5, arg6, arg7);
}
