/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 8/384 (5 words differ).
 * First differing words at +0xF8, +0xFC, +0x100, +0x10C.
 * Use the shared span record and the two-word address aggregate. Verify the total span lengths and header capacity.
 * Reproduce with python3 tools/check_func.py --version pal func_01EBECA0 nonmatching/pal/net/func_01EBECA0.c --diff
 */
#include "pal/net_peers.h"

typedef struct {
    s32 hi;
    s32 lo;
} PalNetAddress;
typedef struct {
    u8 *handle;
    u8 pad04[0x54];
    u16 *packet;
    u8 pad5C[0x10];
    u32 capacity;
} PalNetPacketSender;

extern s32 func_01EA8BA0(PalNetAddress);
extern s32 func_01EA7830(u8 *handle, PalNetAddress address, s32 kind, s32 data, s32 size, s32 *out);
extern void *func_0011A370(void *dest, const void *source, s32 size);

s32 func_01EBECA0(PalNetPacketSender *sender, u64 address, s32 kind, PalNetSpans *spans) {
    s32 result = 0xD2F2;

    struct {
        union {
            u64 raw;
            PalNetAddress parts;
        } addr;
        u16 flags, size;
        s32 out;
    } info;
    info.addr.raw = address;
    info.out = 0;

    if (!sender)
        return 0xD2F2;
    if (func_01EA8BA0(info.addr.parts))
        return 2;
    if (!kind)
        return 2;
    if (!spans)
        return 2;
    if (!spans->total || sender->capacity < (u32)spans->total)
        return 2;

    {
        u16 *packet = sender->packet;
        u16 *header = packet + 1;
        u8 *dest;
        s32 i;

        packet[0] = 0x81C3;
        header[0] = (u16)spans->total & 0x7FF;
        ((u8 *)&info.flags)[0] = ((u8 *)header)[0];
        ((u8 *)&info.flags)[1] = ((u8 *)header)[1];
        info.flags &= 0xF800;
        if (info.flags & 0x6000) {
            info.size = 4;
        } else {
            info.size = 2;
        }
        header[1] = 0;
        dest = (u8 *)packet + info.size + 2;
        for (i = spans->count - 1; i >= 0; i--) {
            PalNetSpan *span = &spans->v[i];
            if (span->data != NULL && span->size != 0) {
                func_0011A370(dest, span->data, span->size);
                dest += span->size;
            }
        }
        result = func_01EA7830(sender->handle, info.addr.parts, kind, (s32)sender->packet,
                               info.size + spans->total + 2, &info.out);
    }
    return result;
}
