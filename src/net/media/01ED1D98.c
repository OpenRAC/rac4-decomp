/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u8 pad[0x78]; u8 unk78; } Type2;
typedef struct { u8 pad[0x474]; s32 unk474; } Type1;
typedef struct {
    u8 pad[0x38];
    s32 (*unk38)(s32);
    u8 pad3C[0x28];
    s32 (*unk64)(s32, s32);
} Vtbl;

extern Type2 *net_media_get_session(Type1 *arg0);
extern Vtbl *net_transport_api;

/* Leaves the current media channel and calls the transport's shutdown entry for the connection.
   Returns 0, or 0x17 without a session. */
s32 func_01ED1D98(Type1 *conn) {
    Type2 *media = net_media_get_session(conn);

    if (media == 0)
        return 0x17;
    if (media->unk78 != 0xFF)
        net_transport_api->unk64(conn->unk474, media->unk78);
    net_transport_api->unk38(conn->unk474);
    return 0;
}
