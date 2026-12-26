/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 str_svtag_module_list_cpp[];
extern s32 web_get_heap(s32);
extern s32 heap_alloc(s32, s32, s32, s32, s32);

/* Allocates size bytes for the factory registry from the default heap. */
s32 ui_factory_registry_alloc(s32 size)
{
    return heap_alloc(web_get_heap(size), size, 0, 0x51, (s32)str_svtag_module_list_cpp);
}
