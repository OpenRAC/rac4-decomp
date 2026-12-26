/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"
#include "names/net.h"

s32 web_get_heap();
s32 heap_free();

/* Frees a factory registry block to the default heap. */
s32 ui_factory_registry_free(s32 block) {
    s32 result = web_get_heap();
    return heap_free(result, block);
}
