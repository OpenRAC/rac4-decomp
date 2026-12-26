/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 str_cplugin_manager_cpp[];
extern s32 web_get_heap(s32);
extern s32 heap_alloc(s32, s32, s32, s32, s32);

/* Allocates a block of the given size from the heap and returns it. */
s32 web_plugin_manager_alloc(s32 arg0)
{
    return heap_alloc(web_get_heap(arg0), arg0, 0, 0xDD, (s32)str_cplugin_manager_cpp);
}
