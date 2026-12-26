/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern void dme_get_key(s32, void *);
extern s32 net_link_queue_message(s32, s32, s32, void *, s32, s32);
/* Sends 64 bytes from `dme_get_key` as message type 0x12, probably the local security key. */
s32 net_link_send_key(s32 link) {
    u8 key[0x40];
    dme_get_key(0, key);
    return net_link_queue_message(link, 0x12, 0xFFFF, key, 0x40, 0xC0);
}
