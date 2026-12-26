/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"
/* Resets the net slot table and polls the four net objects, recording a status for each. */

typedef struct DmeConnection {
    char _p0[0x454];
    s32 link_state;
    char _p458[0x10];
    s32 connection_type;
    char _p46C[0x4];
    s32 session_handle;
    s32 transport_handle;
} DmeConnection;

typedef struct {
    DmeConnection *obj;
    s32 status;
} Slot;

typedef struct {
    s32 size;
    Slot slots[4];
    s32 transport_status;
} DmePollReport;

typedef struct {
    char _p0[0x14];
    s32 peer_handle;
} DmeRuntime;

typedef struct {
    char _p0[0x64];
    s32 (*f64)(s32);
    s32 (*f68)(s32);
} PeerTransportPollApi;

typedef struct {
    char _p0[0x1C];
    s32 (*update)(s32, s32);
} NetSessionPollApi;

typedef struct {
    char _p0[0x40];
    s32 (*update)(s32);
} TransportPollApi;

typedef struct {
    s32 (*update)(DmeConnection *, s32);
    char _p4[0x14];
    s32 (*is_active)(DmeConnection *);
} DmeStreamPollApi;

extern void libc_memset(void *, s32, s32);
extern DmeConnection *dme_connection_at(u32);
extern s32 dme_map_transport_error(s32);
extern s32 rt_socket_update(void);
extern s32 dme_peer_transport_initialized;
extern PeerTransportPollApi *D_00167FC0;
extern DmeRuntime *dme_runtime_pal;
extern NetSessionPollApi *D_00167FAC;
extern TransportPollApi *net_transport_api_pal;
extern DmeStreamPollApi *dme_stream_api_pal;
extern s32 dme_transport_poll_results[4];
extern DmePollReport dme_poll_report;

/* Polls all transports and each of the four connections with the given mode, records a status
   per connection in the poll report and returns the last error (0 when all are fine). */
s32 dme_poll_transports(s32 mode) {
    s32 size = sizeof(DmePollReport);
    s32 error = 0;
    s32 status;
    u8 i;
    DmeConnection *connection;

    libc_memset(dme_transport_poll_results, 0, sizeof(dme_transport_poll_results));
    libc_memset(&dme_poll_report, 0, size);
    dme_poll_report.size = size;
    if (dme_peer_transport_initialized != 0) {
        if (mode != 0) {
            status = D_00167FC0->f68(dme_runtime_pal->peer_handle) != 0 ? 0x25 : 0;
        } else {
            status = D_00167FC0->f64(dme_runtime_pal->peer_handle) != 0 ? 0x25 : 0;
        }
        if (status != 0) {
            dme_poll_report.transport_status = status;
            return status;
        }
        if (dme_poll_report.transport_status != 0) {
            error = dme_poll_report.transport_status;
        }
    }
    for (i = 0; i < 4; i++) {
        connection = dme_connection_at(i);
        dme_poll_report.slots[i].obj = connection;
        dme_poll_report.slots[i].status = 0;
        if (connection == 0) {
            continue;
        }
        if (connection->link_state == 1 || connection->link_state == 2) {
            if (connection->connection_type != 2) {
                status = dme_map_transport_error(D_00167FAC->update(connection->session_handle, mode));
                if (status != 0) {
                    dme_poll_report.slots[i].status = status;
                    error = status;
                    continue;
                }
            }
            if (connection->transport_handle != 0 && mode != 0) {
                status = net_transport_api_pal->update(connection->transport_handle) != 0 ? 0x25 : 0;
                if (status != 0) {
                    dme_poll_report.slots[i].status = status;
                    error = status;
                    continue;
                }
            }
            if (dme_transport_poll_results[i] != 0) {
                dme_poll_report.slots[i].status = 0xC;
                error = 0xC;
                continue;
            }
        }
        if (dme_stream_api_pal != 0 && dme_stream_api_pal->is_active(connection) != 0) {
            status = dme_stream_api_pal->update(connection, mode);
            if (status != 0) {
                dme_poll_report.slots[i].status = status;
                error = status;
            }
        }
    }
    rt_socket_update();
    return error;
}
