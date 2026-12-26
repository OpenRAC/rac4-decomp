/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 str_svchronograph_cpp[];
extern s32 web_get_heap(s32);
extern s32 heap_alloc(s32, s32, s32, s32, s32);

/* Allocates size bytes from the heap returned by `web_get_heap`. */
s32 timer_alloc(s32 size)
{
    return heap_alloc(web_get_heap(size), size, 0, 0x5D, (s32)str_svchronograph_cpp);
}
