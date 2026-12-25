/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
/* Calls `dme_heap_calloc` with the address of a local slot and 0x24; if the slot came back non-NULL, writes 1 through it and returns it, else NULL. */
extern void dme_heap_calloc(void *, s32);

s32 *rt_socket_allocate(void) {
    s32 *socket = NULL;

    dme_heap_calloc(&socket, 0x24);
    if (socket != NULL) {
        *socket = 1;
        return socket;
    }
    return NULL;
}
