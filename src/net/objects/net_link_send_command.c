/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[8];
    s32 session;
    s32 mode;
} Link;

typedef struct {
    u8 pad00[0x3C];
    s32 (*send)(s32, s32, u8 *, u32);
} Driver;

extern Driver *net_callbacks;
extern void *libc_memset(void *, s32, u32);
extern void libc_memcpy(void *, void *, u32);
extern s32 net_session_query_encryption(s32);
extern s32 dme_write_u8(u8 *, s32);
extern s32 dme_write_le16(u8 *, u16);
extern void dme_write_le32(u8 *, s32);
extern s32 net_link_send_all(Link *, u8 *, s32, s32);

/* Builds a message with a command byte and length, pads and maps the payload when the peer needs it, and sends it. */
s32 net_link_send_command(Link *link, void *data, u32 length, u32 command) {
    u8 buffer[0x48];
    u8 *cursor;
    s32 header;
    s32 handle;
    s32 remote;

    cursor = buffer;
    libc_memset(buffer, 0, sizeof(buffer));
    handle = net_session_query_encryption(link->session);
    remote = handle != 0;
    if (length == 0) {
        remote = 0;
    }
    if (remote && link->mode != 1) {
        return 0xCB31;
    }
    command &= 0x7F;
    if (remote) {
        command |= 0x80;
    }
    header = 3;
    dme_write_u8(cursor, command & 0xFF);
    dme_write_le16(cursor + 1, length);
    cursor += 3;
    if (remote) {
        cursor += 4;
        header = 7;
    }
    if (length != 0) {
        libc_memcpy(cursor, data, length);
    }
    if (remote) {
        if ((handle & 0xE0000000) == 0xE0000000) {
            u32 rounded = length + 0x3F;
            rounded -= rounded & 0x3F;
            if (length < rounded) {
                u32 pad = rounded - length;
                libc_memset(cursor + length, 0, pad);
                length = rounded;
            }
        }
        handle = net_callbacks->send(link->session & 0x7FFFFFFF, 0xFFFF, cursor, length);
        dme_write_le32(cursor - 4, handle);
    }
    header += length;
    return net_link_send_all(link, buffer, header, 10000);
}
