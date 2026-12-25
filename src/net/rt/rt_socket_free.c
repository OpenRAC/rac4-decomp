/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_heap_free(s32*);

/* Releases a socket record and returns the result of the free. */
s32 rt_socket_free(s32 socket) {
    s32 pointer = socket;
    return dme_heap_free(&pointer);
}
