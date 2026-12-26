/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_heap_resize_hook;

/* Stores a value in a global beside the heap hooks and returns 0. */
s32 dme_heap_set_resize_hook(s32 value) {
    dme_heap_resize_hook = value;
    return 0;
}
