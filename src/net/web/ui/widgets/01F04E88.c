/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern u8 D_0019E160[];
extern s32 web_get_heap(s32);
extern s32 func_01EF04A4(s32, s32, s32, s32, s32);

/* Allocates a block of the given size from the heap and returns it. */
s32 func_01F04E88(s32 arg0)
{
    return func_01EF04A4(web_get_heap(arg0), arg0, 0, 0xDD, (s32)D_0019E160);
}
