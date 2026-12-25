/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_free_slot(s32*);

/* Releases a connection that could not be put into a slot. Returns the result of the free. */
s32 dme_free_unlinked_connection(s32 connection) {
    s32 pointer = connection;
    return dme_free_slot(&pointer);
}
