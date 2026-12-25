/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern u8 D_0019B160[];
extern s32 web_get_heap(s32);
extern s32 func_01EF04A4(s32, s32, s32, s32, s32);

/* Allocates `size` bytes, 8-byte aligned, from the web heap on behalf of the secure connection
   code. */
s32 func_01EE5000(s32 size)
{
    return func_01EF04A4(web_get_heap(size), size, 8, 0x4F, (s32)D_0019B160);
}
