/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern void net_peer_get_address(void *, u16, s32, void *, void *);
extern s32 rt_addresses_equal(u64, u64);

typedef struct __attribute__((packed)) P8 { u64 v; } P8;

/* Finds the peer whose second address and port match the description at description and writes its
   index to *out_index (0xFFFE when none). */
s32 net_session_find_peer_by_address(void *session, void *description, u16 *out_index) {
    u64 buf[2];
    s32 port;
    u16 index;
    s32 matched;
    u64 k0, k1;

    *out_index = -2;
    if (session == NULL) {
        return 2;
    }
    if (*(u16 *)((u8 *)session + 0x19C) != 0) {
        index = 0;
        do {
            matched = 0;
            net_peer_get_address(session, index, 0, buf, &port);
            k0 = ((P8 *)description)->v;
            rt_addresses_equal(((P8 *)buf)->v, k0);
            net_peer_get_address(session, index, 1, buf, &port);
            k1 = ((P8 *)((u8 *)description + 8))->v;
            if (rt_addresses_equal(((P8 *)buf)->v, k1) != 0) {
                matched = port == *(s32 *)((u8 *)description + 0x14);
            }
            if (matched != 0) {
                *out_index = index;
                return 0;
            }
            index = (index + 1) & 0xFFFF;
        } while (index < *(u16 *)((u8 *)session + 0x19C));
    }
    return 0;
}
