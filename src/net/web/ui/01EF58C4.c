/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"

extern u8 D_0019C8E0[];
extern s32 func_01EF04A4(s32, s32, s32, s32, s32, s32, s32, s32);

/* Allocates an object of the given size from the given heap. */
s32 func_01EF58C4(s32 size, s32 heap, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return func_01EF04A4(heap, size, 0, 0x18, (s32)D_0019C8E0, arg5, arg6, arg7);
}
