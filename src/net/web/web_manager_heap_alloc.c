/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 str_svbrowser_cpp[];
extern s32 web_get_heap(s32);
extern s32 heap_alloc(s32, s32, s32, s32, s32);

/* Allocates `size` bytes from the web heap on behalf of the manager code. */
s32 web_manager_heap_alloc(s32 size)
{
    return heap_alloc(web_get_heap(size), size, 4, 0xC0, (s32)str_svbrowser_cpp);
}
