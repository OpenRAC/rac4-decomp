/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 https_connection_free(void **);
void http_connection_destroy(void *, s32);
s32 urischeme_unregister();
extern s32 https_connection_vtable[];

/* Destroys a secure connection, and frees it when bit 0 of `flags` is set. */
void https_connection_destroy(void **connection, s32 flags) {
    *connection = https_connection_vtable;
    urischeme_unregister();
    http_connection_destroy(connection, 0);
    if (flags & 1) {
        https_connection_free(connection);
    }
}
