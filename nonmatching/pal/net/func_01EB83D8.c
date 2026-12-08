/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss. SIZE ours 184 / disc 172.
 * Historical compiled precursor: SIZE ours 156 / disc 172.
 *
 * The descriptor advertises four bytes and the downstream copy can consume all four. This
 * draft initializes the reserved byte to zero. The origin of the fourth byte in retail remains
 * unproven.
 *
 * The archive writes the existing state padding via the byte-copy helper to avoid an
 * incompatible typed store.
 *
 * Reproduce from the clone root:
 *   python3 tools/check_func.py --version pal func_01EB83D8__pal nonmatching/pal/net/func_01EB83D8.c --diff
 */
#include "pal/net_peers.h"

extern void *func_0011A370(void *out, const void *in, u32 size);

typedef struct Ctx_19C Ctx_19C;
typedef struct Item_14 Item_14;
extern s32 func_01EBAEE0(Ctx_19C *, Item_14 **, u32, u16, s32);

typedef struct {
    u16 header;
    u8 value;
    u8 reserved;
} PeerStatePacket;

/* Sends the new peer state to the active entries. */
s32 func_01EB83D8__pal(PalNetPeerState *state, s32 value)
{
    PalNetSpans spans;
    PeerStatePacket packet;
    s32 result = 2;

    packet.header = func_01EB8E98(2, 4);
    packet.value = value;
    packet.reserved = 0;
    if (state != 0) {
        spans.total = 0;
        spans.count = 0;
        func_0011A370(&state->pad1B4[4], &value, sizeof(value));
        spans.v[0].data = &packet;
        spans.v[0].size = sizeof(packet);
        spans.total += sizeof(packet);
        spans.count++;
        result = func_01EBAEE0((Ctx_19C *)state, 0, 0, 0xF000, (s32)&spans);
        if (result != 0 && result != 0xD2F3) {
            return result;
        }
        return 0;
    }
    return result;
}
