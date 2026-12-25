/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern void *D_0016A074;
extern void (*D_00199184)(void *);
/* Frees the block from `net_get_scratch` if there is one. */
void net_free_scratch(void) {
    if (D_0016A074 != 0) {
        D_00199184(D_0016A074);
        D_0016A074 = 0;
    }
}
