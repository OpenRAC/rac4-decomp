/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 net_saved_payload_type;
extern u8 net_saved_payload_type_2d[];
extern u8 net_saved_payload_type_12[];

/* Copies the saved payload of type 0x2D or 0x12 to the buffer; does nothing for other types. */
void net_load_saved_payload(u8 *buffer) {
    if (net_saved_payload_type == 0x12)
        goto L12;
    if (net_saved_payload_type == 0x2D)
        libc_memcpy(buffer, net_saved_payload_type_2d, 0xC4);
    goto out;
L12:
    libc_memcpy(buffer, net_saved_payload_type_12, 0xEC);
out:
    return;
}
