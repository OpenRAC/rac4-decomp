/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 str_svsock_cpp[];
extern s32 heap_alloc(s32, s32, s32, s32, s32, s32, s32, s32);

/* Allocates an object of the given size from the given heap. */
s32 svsock_alloc(s32 size, s32 heap, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return heap_alloc(heap, size, 0, 0x18, (s32)str_svsock_cpp, arg5, arg6, arg7);
}
