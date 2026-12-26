/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"
#include "names/net.h"

s32 web_get_heap();
s32 heap_free();

/* Frees a block through the heap. */
s32 web_download_manager_free(s32 arg0) {
    s32 result = web_get_heap();
    return heap_free(result, arg0);
}
