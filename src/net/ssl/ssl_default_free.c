/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_heap_free(s32*);

/* Default release routine of the secure-link library. */
s32 ssl_default_free(s32 block) {
    s32 val = block;
    return dme_heap_free(&val);
}
