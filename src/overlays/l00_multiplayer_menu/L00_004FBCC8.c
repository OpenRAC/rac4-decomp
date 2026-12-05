/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004BFEC8). */
/* OpenSSL ssl23_read_bytes (s23_pkt.c) */
typedef struct Type2 {
    u8 pad0[0xC];
    s32 rbio;
    u8 pad10[0x18 - 0x10];
    s32 rwstate;
    u8 pad1C[0x48 - 0x1C];
    u8 *packet;
    u32 packet_length;
} Type2;

extern s32 func_L00_00516990(s32, u8 *, s32);

s32 func_L00_004FBCC8(Type2 *s, s32 n) {
    u8 *p;
    s32 j;

    if (s->packet_length < (u32)n) {
        p = s->packet;
        for (;;) {
            s->rwstate = 3;
            j = func_L00_00516990(s->rbio, &p[s->packet_length], n - s->packet_length);
            if (j <= 0) {
                return j;
            }
            s->rwstate = 1;
            s->packet_length += j;
            if (s->packet_length >= (u32)n) {
                return s->packet_length;
            }
        }
    }
    return n;
}
