/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern u8 D_0019C7A8[];
extern s32 web_get_heap(s32);
extern s32 func_01EF04A4(s32, s32, s32, s32, s32);

/* Allocates size bytes for a widget factory from the default heap. */
s32 func_01EF3654(s32 size)
{
    return func_01EF04A4(web_get_heap(size), size, 0, 0xC, (s32)D_0019C7A8);
}
