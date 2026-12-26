/* cflags: @ee32-040921 @eeas -Os -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0; s32 f4; } Address;
typedef struct { char b[8]; } AddressBytes;
typedef struct {
    s32 type;
    char pad4[0xC];
    AddressBytes peer_address;
    s32 f18;
    u8 *socket;
} Link;

extern s32 rt_socket_send(u8 *, u8 *, u32, u32 *);
extern s32 rt_socket_send_to(u8 *, AddressBytes, s32, u8 *, u32, u32 *);
extern u32 net_records_fit_size(u8 *, u32, u32);

/* Sends a buffer over a link, in pieces of at most 0x1000 bytes on a stream and of whole packets of at most 0x248 bytes on a datagram link. */
s32 net_link_send_data(Link *link, u8 *data, u32 size, u32 *sent) {
    s32 result;
    s32 error;

    *sent = 0;
    if (link->type == 0) {
        if (size > 0x1000) {
            size = 0x1000;
        }
        error = rt_socket_send(link->socket, data, size, sent);
        if (error != 0) {
            result = error;
            goto done;
        }
    } else if (link->type == 1) {
        size = net_records_fit_size(data, size, 0x248);
        if (size != 0) {
            error = rt_socket_send_to(link->socket, link->peer_address, link->f18, data, size, sent);
            if (error != 0) {
                result = error;
                goto done;
            }
        }
    } else {
        result = 4;
        goto done;
    }
    result = 0;
done:
    return result;
}
