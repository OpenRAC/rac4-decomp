/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern u8 D_0019C6A0[];
extern s32 web_get_heap(s32);
extern s32 func_01EF04A4(s32, s32, s32, s32, s32);

/* Allocates size bytes for the factory registry from the default heap. */
s32 func_01EF2DB8(s32 size)
{
    return func_01EF04A4(web_get_heap(size), size, 0, 0x51, (s32)D_0019C6A0);
}
