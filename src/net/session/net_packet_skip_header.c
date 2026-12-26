/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Return the payload after a string header: a length word follows when bit 14 is set. */
u8 *net_packet_skip_header(u8 *data)
{
    u16 length;

    if (*(u16 *)data & 0x4000) {
        *&length = *(u16 *)(data + 2);
        return (u8 *)((u32)data + (length * 2 + 4));
    }
    return data + 2;
}
