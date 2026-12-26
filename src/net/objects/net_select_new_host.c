/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_get_client(s32 *table, u32 index);
extern s32 net_set_host_index(void *arg0, s32 arg1);
extern void net_assign_peer_ranges(void *, s32, s32, s32);
extern u8 *net_object_context[];

/* Makes the connected client with the lowest join order (other than `arg1`) the new host,
   reports it, and sends ranges to clients still waiting. `*out_host` gets its index, or 0x100 if
   there is none. */
s32 net_select_new_host(s32 *conn, u32 leaving_client, s32 *out_host) {
    s32 event[3];
    s32 i;
    u32 best_order;
    u32 order;
    s32 k;
    u8 *peer;
    void (*callback)(s32 *);

    best_order = 0x0FFFFFFF;
    if (leaving_client >= 0x100) {
        return 0x17;
    }
    if (out_host == 0) {
        return 0x17;
    }
    *out_host = 0x100;
    if (conn == 0) {
        return 0x17;
    }
    for (i = 0; i < 0x100; i++) {
        if (leaving_client == i) {
            continue;
        }
        peer = (u8 *)dme_get_client(conn, i);
        if (peer == 0 || *(s32 *)(peer + 0xC) != 4) {
            continue;
        }
        order = *(u32 *)(peer + 0x1C);
        if (order != 0 && order < best_order) {
            *out_host = i;
            best_order = order;
        }
    }
    if (*out_host != 0x100) {
        peer = (u8 *)dme_get_client(conn, *out_host);
        if (peer == 0) {
            return 0x17;
        }
        k = *out_host;
        *(s32 *)(peer + 0xC) = 5;
        net_set_host_index(conn, k);
        callback = *(void (**)(s32 *))(net_object_context[0] + 0x150);
        if (callback != 0) {
            event[2] = *(s32 *)(net_object_context[0] + 0x154);
            event[1] = *out_host;
            event[0] = (s32)conn;
            callback(event);
        }
        i = 0;
        if (*(s32 *)((u8 *)conn + 0x460) > 0) {
            do {
                peer = (u8 *)dme_get_client(conn, i);
                if (peer != 0 && *(s32 *)(peer + 0x20) != 0 && *(s32 *)(peer + 0xC) == 3 && *out_host != i) {
                    net_assign_peer_ranges(conn, i, *(s32 *)(peer + 0x10), *(s32 *)(peer + 0x14));
                }
                i++;
            } while (i < *(s32 *)((u8 *)conn + 0x460));
        }
    }
    return 0;
}
