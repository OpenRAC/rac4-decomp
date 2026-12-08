/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss. SIZE ours 160 / disc 172.
 *
 * The four-byte span may be copied in full. This draft supplies a zero reserved byte; the
 * source of that byte in retail is unproven. The caller must pass a valid owner and the live
 * peer table.
 *
 * Reproduce from the clone root:
 *   python3 tools/check_func.py --version pal func_01EBB030__pal nonmatching/pal/net/func_01EBB030.c --diff
 */
#include "pal/net_peers.h"

typedef struct {
    u16 header;
    u8 selection;
    u8 reserved;
} Packet;

/* Send the selection byte to the indexed peer. */
s32 func_01EBB030__pal(PalNetPeerState *owner, u16 index)
{
    if ((u32)index < owner->peer_count) {
        Packet packet;
        PalNetSpans spans;

        packet.header = func_01EB8E98(2, sizeof(packet));
        spans.count = 1;
        spans.total = sizeof(packet);
        packet.selection = owner->pad1B4[4];
        packet.reserved = 0;
        spans.v[0].data = &packet;
        spans.v[0].size = sizeof(packet);


        return func_01EBAE58(owner, &owner->peers[index], 0xF000, &spans);
    }
    return 0xD4E6;
}
