/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_strncpy(void *, const void *, unsigned int);
/* Copies the 16-byte name from the payload into the connection. Returns 16, or -1 without a
   connection. */
s32 dme_handle_name(char *connection, s32 a1, s32 a2, void *payload) {
    if (connection == 0) {
        return -1;
    }
    libc_strncpy(connection + 0x418, payload, 0x10);
    return 0x10;
}
