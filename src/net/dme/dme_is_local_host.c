/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_connection_at(u32 index);
extern s32 net_transport_api[];

/* Sets found to 1 when the local index matches the host index on the connection's peer session,
   or on any of the four connections when connection is null. Returns 0, 0x17 without an output
   or 0x25 on failure. */
s32 dme_is_local_host(u8 *connection, s32 *found) {
    u16 local_index = 0xFFFE;
    u16 host_index = 0xFFFE;
    s32 i;
    u8 *slot_connection;

    if (found == NULL) {
        return 0x17;
    }
    *found = 0;
    if (connection == NULL) {
        i = 0;
        do {
            slot_connection = (u8 *)dme_connection_at(i++);
            if (slot_connection != NULL) {
                s32 **api = (s32 **)net_transport_api;
                if (((s32 (*)(s32, u16 *))(*api)[6])(*(s32 *)(slot_connection + 0x474), &local_index) != 0) {
                    return 0x25;
                }
                if (((s32 (*)(s32, u16 *))(*api)[5])(*(s32 *)(slot_connection + 0x474), &host_index) != 0) {
                    return 0x25;
                }
                if (host_index != 0xFFFE && local_index == host_index) {
                    *found = 1;
                    break;
                }
            }
        } while (i < 4);
        return 0;
    }
    {
        s32 **api = (s32 **)net_transport_api;
        if (((s32 (*)(s32, u16 *))(*api)[6])(*(s32 *)(connection + 0x474), &local_index) != 0) {
            return 0x25;
        }
        if (((s32 (*)(s32, u16 *))(*api)[5])(*(s32 *)(connection + 0x474), &host_index) != 0) {
            return 0x25;
        }
    }
    if (host_index != 0xFFFE && local_index == host_index) {
        *found = 1;
    }
    return 0;
}
