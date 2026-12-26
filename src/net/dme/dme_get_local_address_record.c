/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u8 b[8]; } BinaryAddress;
typedef struct { char _p0[0x84]; u16 port; } Iface;
typedef struct { char _p0[0x1C]; s32 (*f1C)(s32, u16 *); } NetOps;
typedef struct { char _p0[0x468]; s32 connection_type; char _p46C[8]; s32 transport_session; } Peer;
typedef struct { s32 f0; NetConfiguredAddressValue f4; char _pC[8]; u32 f14; } Info_18;
extern NetOps *net_transport_api;
extern Iface *D_00167F40;
/* Fills an address record with the default address and port, and for a peer-type connection adds
   its second port in the upper half. Returns 0 or the peer error. */
s32 dme_get_local_address_record(Info_18 *record, Peer *connection) {
    u16 port;
    s32 status;
    dme_default_address(&record->f4);
    record->f0 = 4;
    record->f14 = 0;
    if (net_transport_api != 0) {
        record->f14 = D_00167F40->port;
    }
    if (connection != 0) {
        if (connection->connection_type == 2) {
            port = 0;
            status = net_transport_api->f1C(connection->transport_session, &port);
            if (status != 0) {
                return status;
            }
            record->f0 = 6;
            record->f14 |= port << 16;
        } else {
            record->f14 = 0;
        }
    }
    return 0;
}
