/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef NetAddressWords Id;

typedef struct Ent {
    void *p;
    s32 len;
} Ent;

typedef struct DmePieceList {
    Ent ent[8];
    u32 total_size;
    s32 piece_count;
} DmePieceList;

typedef struct DmeRuntime {
    u8 pad0[0x14];
    s32 peer_handle;
} DmeRuntime;

typedef struct PeerTransportApi {
    u8 pad0[0x4C];
    s32 (*send_to)(s32, Id, s32, DmePieceList *);
} PeerTransportApi;

extern DmeRuntime *dme_runtime[];
extern PeerTransportApi *D_00167F40[];

/* Sends a payload list to an address, adding a two-byte header with the group and message id and
   removing it afterwards. Returns 0, 0x17 on bad arguments, 0x1F when too large or 0x25 on a
   send error. */
s32 dme_send_address_record(Id address, s32 port, u32 group, u32 message_id, DmePieceList *segments) {
    u8 header[2];
    s32 r;
    s32 n;
    s32 k;
    s32 i;

    if (group >= 6) {
        return 0x17;
    }
    if (message_id >= 0x100) {
        return 0x17;
    }
    if (segments == NULL) {
        return 0x17;
    }
    if (segments->total_size == 0) {
        return 0x17;
    }
    if (segments->total_size >= 0x1FF) {
        return 0x1F;
    }
    if (rt_address_is_empty(address) != 0) {
        return 0x17;
    }
    header[0] = group;
    header[1] = message_id;
    i = segments->piece_count;
    if (i < 8) {
        segments->ent[i].len = 2;
        segments->ent[i].p = header;
        segments->total_size = segments->total_size + 2;
        segments->piece_count = segments->piece_count + 1;
    }
    n = D_00167F40[0]->send_to(dme_runtime[0]->peer_handle, address, port, segments);
    k = segments->piece_count - 1;
    r = n == 0 ? 0 : 0x25;
    segments->piece_count = k;
    segments->total_size = segments->total_size - segments->ent[k].len;
    return r;
}
