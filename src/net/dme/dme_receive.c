/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x46C]; s32 transport_slot; } DmeConnection;
extern s32 dme_transport_poll_results[];
s32 dme_dispatch(DmeConnection *, s32, s32, s32, s32, s32);
/* Dispatches received data and records the result for the connection slot. */
void dme_receive(s32 index, DmeConnection *connection, s32 client, s32 data, s32 size) {
    s32 result = dme_dispatch(connection, index, client, data, size, 0);
    if (connection != 0) {
        dme_transport_poll_results[connection->transport_slot] = result;
    }
}
