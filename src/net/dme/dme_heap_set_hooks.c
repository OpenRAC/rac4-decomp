/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_allocate_hook;
extern s32 dme_release_hook;

/* Installs the allocation and release hooks. Returns 0. */
s32 dme_heap_set_hooks(s32 allocate, s32 release) {
    dme_allocate_hook = allocate;
    dme_release_hook = release;
    return 0;
}
