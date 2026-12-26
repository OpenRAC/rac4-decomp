/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 str_svuristore_cpp[];
extern s32 web_get_heap(s32);
extern s32 heap_alloc(s32, s32, s32, s32, s32);

/* Allocates a block of the given size from the heap and returns it. */
s32 ui_string_table_alloc(s32 arg0)
{
    return heap_alloc(web_get_heap(arg0), arg0, 0, 0x4A, (s32)str_svuristore_cpp);
}
