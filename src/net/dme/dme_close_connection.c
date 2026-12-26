/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[4]; void (*close)(s32); } TransportCloseApi;
typedef struct {
    char _p0[0x400];
    s32 local_client;
    s32 local_client_id;
    s32 f408;
    char _p40C[0x2C];
    s32 client_join_callback;
    s32 client_join_user_data;
    s32 f440;
    s32 f444;
    s32 status_callback;
    s32 status_user_data;
    s32 status_flags;
    s32 link_state;
    s32 f458;
    s32 pending_client_count;
    char _p460[0x14];
    s32 transport_handle;
} DmeConnection;
extern TransportCloseApi *net_transport_api;
extern void *dme_get_client(DmeConnection *, u32);
extern void *libc_memset(void *, s32, s32);
extern void dme_destroy_connection(DmeConnection *);
/* Closes the peer transport of a connection, clears its client records and fields and frees its
   slot. Returns 0. */
s32 dme_close_connection(DmeConnection *connection) {
    u32 i = 0;
    void *client;
    if (connection->transport_handle != 0) {
        net_transport_api->close(connection->transport_handle);
        connection->transport_handle = 0;
    }
    for (; i < 256; i++) {
        client = dme_get_client(connection, i);
        if (client != 0) {
            libc_memset(client, 0, 0x2C);
        }
    }
    connection->local_client_id = 256;
    connection->f408 = 256;
    connection->f458 = -1;
    connection->link_state = 0;
    connection->local_client = 0;
    connection->client_join_callback = 0;
    connection->client_join_user_data = 0;
    connection->f440 = 0;
    connection->f444 = 0;
    connection->status_callback = 0;
    connection->status_user_data = 0;
    connection->status_flags = 0;
    connection->pending_client_count = 0;
    dme_destroy_connection(connection);
    return 0;
}
