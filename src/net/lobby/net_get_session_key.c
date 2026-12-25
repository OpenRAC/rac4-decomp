/* cflags: @ee296 -O2 -G0 */
#include "net_request.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 libc_strncpy(s8 *, s8 *, s32);

/* Copies the 17-byte session key to the buffer and returns 0, or -11 when there is none. */
s32 net_get_session_key(s8 *out_key) {
    if (net_session_key[0] == 0) {
        return -0xB;
    }
    libc_strncpy(out_key, net_session_key, 0x11);
    return 0;
}
