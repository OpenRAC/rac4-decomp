/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. SIZE ours 360 / disc 384.
 *
 * The PAL stack places the aligned address aggregate and both header halfwords differently. The reverse span-copy loop follows the PAL guards.
 * Keep the two-word address aggregate by value for the existing C callees 01EA8BA0 and 01EA7830. The draft assumes valid span lengths and packet capacity.
 * 0/3 checked references match at their offsets. 3/3 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EBECA0 nonmatching/pal/net/func_01EBECA0.c --diff
 */
#include "common.h"

typedef struct {
    void *data;
    s32 size;
} PalNetSpan;

typedef struct {
    PalNetSpan v[8];
    s32 total;
    s32 count;
} PalNetSpans;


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
extern s32 func_01EA7830(u8 *handle, PalNetAddress address, s32 kind, s32 data,
                        s32 size, s32 *out);
extern void func_0011A370(void *dest, const void *source, s32 size);

/* Packs the spans in reverse order and sends the assembled packet. */
s32 func_01EBECA0(PalNetPacketSender *sender, PalNetAddress address, s32 kind,
                  PalNetSpans *spans)
{
    s32 result = 0xD2F2;
    PalNetAddress target = address;
    union {
        u16 value;
        u8 bytes[2];
    } flags;
    u16 header_size;
    s32 out = 0;

    if (sender != NULL) {
        result = 2;
        if (func_01EA8BA0(target) == 0 && kind != 0 && spans != NULL && spans->total != 0) {
            if (sender->capacity >= (u32)spans->total) {
                u16 *packet = sender->packet;
                u8 *dest;
                s32 i;

                packet[0] = 0x81C3;
                packet[1] = (u16)spans->total & 0x7FF;
                flags.bytes[0] = ((u8 *)&packet[1])[0];
                flags.bytes[1] = ((u8 *)&packet[1])[1];
                flags.value &= 0xF800;
                if (flags.value & 0x6000) {
                    header_size = 4;
                } else {
                    header_size = 2;
                }
                packet[2] = 0;
                dest = (u8 *)packet + header_size + 2;
                for (i = spans->count - 1; i >= 0; i--) {
                    PalNetSpan *span = &spans->v[i];
                    if (span->data != NULL && span->size != 0) {
                        func_0011A370(dest, span->data, span->size);
                        dest += span->size;
                    }
                }
                result = func_01EA7830(sender->handle, target, kind, (s32)sender->packet,
                                       header_size + spans->total + 2, &out);
            }
        }
    }
    return result;
}
