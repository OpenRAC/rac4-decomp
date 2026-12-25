/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern u8 D_0019E050[];
extern s32 web_get_heap(s32);
extern s32 func_01EF04A4(s32, s32, s32, s32, s32);

/* Allocates a block of the given size from the heap and returns it. */
s32 func_01F042B8(s32 arg0)
{
    return func_01EF04A4(web_get_heap(arg0), arg0, 0, 0x4A, (s32)D_0019E050);
}
