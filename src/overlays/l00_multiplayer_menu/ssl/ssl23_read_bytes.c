/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004BFEC8). */
/* OpenSSL ssl23_read_bytes (s23_pkt.c) */
typedef struct SslReadState {
    u8 pad0[0xC];
    s32 rbio;
    u8 pad10[0x18 - 0x10];
    s32 rwstate;
    u8 pad1C[0x48 - 0x1C];
    u8 *packet;
    u32 packet_length;
} SslReadState;

extern s32 func_L00_00516990(s32, u8 *, s32);

/* Reads until `n` bytes of the packet are buffered and returns the count, or the failing read
   result. */
s32 ssl23_read_bytes(SslReadState *ssl, s32 n) {
    u8 *packet;
    s32 received;

    if (ssl->packet_length < (u32)n) {
        packet = ssl->packet;
        for (;;) {
            ssl->rwstate = 3;
            received = func_L00_00516990(ssl->rbio, &packet[ssl->packet_length], n - ssl->packet_length);
            if (received <= 0) {
                return received;
            }
            ssl->rwstate = 1;
            ssl->packet_length += received;
            if (ssl->packet_length >= (u32)n) {
                return ssl->packet_length;
            }
        }
    }
    return n;
}
