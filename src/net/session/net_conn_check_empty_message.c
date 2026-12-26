/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_memcmp(void *, void *, s32);
/* Checks that two bytes of the message are zero and that the connection is in state 13. Returns
   0 when both hold, otherwise 0xD2F4 for bad bytes or 0xD2F5 for the wrong state. */
s32 net_conn_check_empty_message(s32 arg0, void *data, s32 *state) {
    s32 result = 0;
    u16 buf;
    if (state == NULL) {
        return 0xD2F3;
    }
    buf = 0;
    if (libc_memcmp(&buf, data, 2) != 0 || *state != 0xD) {
        result = 0xD2F4;
        if (*state != 0xD) {
            result = 0xD2F5;
        }
    }
    return result;
}
