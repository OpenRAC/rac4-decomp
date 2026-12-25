/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

extern void dme_read_le32();
extern void libc_memcpy();

/* Reads a destination address and a length from the message and, when the length matches the
   payload, copies the payload to that address, so a network message can write any memory. */
s32 net_session_handle_memory_write(s32 arg0, s32 arg1, u8 *data, u32 size) {
    s32 hdr[2];

    if (size >= 9) {
        dme_read_le32(data, &hdr[0]);
        dme_read_le32(data + 4, &hdr[1]);
        if (hdr[1] == size - 8) {
            libc_memcpy(hdr[0], data + 8, hdr[1]);
        }
    }
    return 0;
}
