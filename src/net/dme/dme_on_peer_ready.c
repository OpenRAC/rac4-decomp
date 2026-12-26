/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad[0x468];
    s32 connection_type;
} DmeConnection;

typedef struct {
    u8 pad0[0x18];
    s32 (*is_active)(DmeConnection *);
    u8 pad1C[4];
    s32 (*f20)(DmeConnection *, u16);
    u8 pad24[4];
    s32 (*f28)(DmeConnection *);
    u8 pad2C[0x38];
    s32 (*f64)(DmeConnection *, u16);
} DmeStreamApi;

extern void dme_select_or_drop_peer(DmeConnection *, s32, s32, s32, s32);
extern DmeStreamApi *dme_stream_api;

/* Callback for the end of a peer connection: on success it installs the local client, otherwise
   it fails the connect. For server-type connections the result goes to the session hook. */
void dme_on_peer_ready(u16 client, s32 client_count, s32 error, DmeConnection *connection) {
    if (connection == NULL) {
        return;
    }
    if (connection->connection_type == 2) {
        if (error == 0 && client != 0xFFFE) {
            dme_select_or_drop_peer(connection, client, 1, client_count, 0);
            if (dme_stream_api != NULL && dme_stream_api->is_active(connection) != 0) {
                dme_stream_api->f20(connection, client);
            }
        } else {
            dme_select_or_drop_peer(connection, 0x100, 0, 0, 1);
        }
    } else {
        if (dme_stream_api != NULL && dme_stream_api->is_active(connection) != 0) {
            if (error == 0 && client != 0xFFFE) {
                dme_stream_api->f20(connection, client);
            } else {
                dme_stream_api->f28(connection);
                dme_stream_api->f64(connection, 0xFFFE);
            }
        }
    }
}
