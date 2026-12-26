/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"
#include "names/net.h"

s32 web_get_heap();
s32 heap_free();

/* Frees a block back to the web heap. */
s32 https_connection_free(s32 block) {
    s32 result = web_get_heap();
    return heap_free(result, block);
}
