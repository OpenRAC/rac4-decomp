/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "net_configured_address.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef NetAddressWords Pair;
extern s32 dme_peer_connected(void *arg0, s32 arg1, Pair arg2, s32 arg3);
extern s32 dme_peer_disconnected(void *arg0, s32 arg1);
extern s32 *dme_runtime[];
extern u8 *dme_stream_api[];
extern s32 D_00167F40[];

/* Handles a connect or disconnect notice for a client of a connection: the session hook gets the
   first chance, otherwise the client is connected or disconnected here. An empty address does
   nothing. */
s32 dme_on_client_event(void *connection, s32 client, Pair address, s32 connected) {
    u8 **hook;
    s32 result;
    s32 port;
    s32 port_override;

    result = rt_address_is_empty(address);
    if (result == 0) {
        if (connected != 0) {
            port = 0;
            if (D_00167F40[0] != 0) {
                port = ((s32 *)D_00167F40[0])[33];
            }
            *(s32 *)((u32)connection + 0x45C) = *(s32 *)((u32)connection + 0x45C) + 1;
            hook = &dme_stream_api[0];
            if (hook[0] == NULL || ((s32 (*)(void *))((s32 *)hook[0])[6])(connection) == 0 || (result = ((s32 (*)(void *, s32))((s32 *)hook[0])[4])(connection, client)) == 0) {
                port_override = dme_runtime[0][8];
                result = dme_peer_connected(connection, client, address, (port_override == 0) ? port : port_override);
            }
        } else {
            hook = &dme_stream_api[0];
            if (hook[0] == NULL || ((s32 (*)(void *))((s32 *)hook[0])[6])(connection) == 0 || (result = ((s32 (*)(void *, s32))((s32 *)hook[0])[5])(connection, client)) == 0) {
                result = dme_peer_disconnected(connection, client);
            }
        }
    }
    return result;
}
