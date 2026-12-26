/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 *dme_runtime[];
s32 *net_client_record_get(void *, s32);
extern s32 net_object_send_changed_fields(s32, s32, s32);
void net_object_send_state(s32, void *, s32);

// Walks the list at D_1B7258 + 0x12C and queues or flushes each entry that has no slot yet.
void net_update_objects(void) {
    s32 *peer;
    s32 temp_a0;
    s32 temp_v1;
    s32 client;
    u32 local_index;
    u8 *conn;
    u8 *object;

    conn = (u8 *)net_context.session;
    if (conn != NULL) {
        local_index = *(u32 *)(conn + 0x404);
        if (local_index < 0x100U) {
            object = net_context.object_list;
            if (object != NULL) {
                do {
                    temp_a0 = *(s32 *)(object + 0x3C);
                    if (temp_a0 == 0) {
                        net_object_send_state(-1, object, 1);
                    } else {
                        temp_v1 = *(s32 *)(object + 0x38);
                        if (temp_v1 != 0 && (u32)(temp_a0 + temp_v1) < (u32)dme_runtime[0][4]) {
                            net_object_send_state(-1, object, 0);
                        } else {
                            client = 0;
                            if (*(s32 *)(conn + 0x460) > 0) {
                                do {
                                    peer = net_client_record_get(conn, client);
                                    if (peer != NULL && client != (s32)local_index && ((s32 *)*(s32 **)(object + 0x40))[client] == 0 && *peer != 0) {
                                        net_object_send_state(client, object, 1);
                                    }
                                    client += 1;
                                } while (client < *(s32 *)(conn + 0x460));
                            }
                            net_object_send_changed_fields((s32)object, 0, 0);
                        }
                    }
                    object = *(u8 **)(object + 0x4C);
                } while (object != NULL);
            }
        }
    }
}
