/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct C_004C8568 C_004C8568;
extern s32 func_L00_00505F80(C_004C8568 *, s32);

/* In state A, builds the Finished message with the handshake hash and moves to state B; then
   writes the pending handshake bytes. Returns -1 if the hash fails. C adapted from rac3-decomp's func_L39_004EAED8. */
s32 ssl3_send_finished(u8 *ssl, s32 state_a, s32 state_b, s32 sender, s32 sender_len) {
    u8 *msg;
    u8 *f54;
    s32 mac_len;
    u64 r;

    if (*(s32 *)(ssl + 0x30) == state_a) {
        f54 = *(u8 **)(ssl + 0x54);
        msg = *(u8 **)(*(u8 **)(ssl + 0x3C) + 4);
        mac_len = (*(s32 (**)(u8 *, s32, s32, s32, s32, u8 *))(*(u8 **)(*(u8 **)(ssl + 8) + 0x54) + 0x14))(
            ssl, *(s32 *)(f54 + 0xF8), *(s32 *)(f54 + 0xFC), sender, sender_len, msg + 4);
        if (mac_len == 0) {
            return -1;
        }
        r = mac_len;
        *msg++ = 0x14;
        msg[0] = (u8)((r >> 16) & 0xFF);
        msg[1] = (u8)((r >> 8) & 0xFF);
        msg[2] = (u8)(r & 0xFF);
        *(s32 *)(ssl + 0x40) = (s32)r + 4;
        *(s32 *)(ssl + 0x30) = state_b;
        *(s32 *)(ssl + 0x44) = 0;
    }
    return func_L00_00505F80((C_004C8568 *)ssl, 0x16);
}
