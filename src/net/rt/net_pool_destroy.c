#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_memset(void *, s32, s32);
extern s32 dme_heap_free(s32 *);

/* Frees a net object: clears the sub-entry at offset 0x10, releases the node, returns 0 (done) or 2 (null pointer). */
s32 net_pool_destroy(s32 *arg0) {
    s32 var_v0;
    s32 *ptr;

    var_v0 = 2;
    ptr = arg0 + 4;
    if (arg0 != 0) {
        dme_heap_free(ptr);
        libc_memset(arg0, 0, 0x18);
        var_v0 = 0;
    }
    return var_v0;
}
