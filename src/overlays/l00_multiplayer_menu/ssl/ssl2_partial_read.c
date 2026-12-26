/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004C5F70 (src/levels/39_multiplayer_menu/L39_004C5F70.c, GPL-3.0), the same code in both games. */

extern s32 ssl2_error_reason(s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
typedef struct Ssl {
    s32 pad0[15];
    u8 **init_buf;
    s32 init_num;
} Ssl;
/* Handles the result of a partial SSL 2 handshake read: if the bytes start an error message,
   records its reason code, then adds the count to the read position. Returns a negative result
   unchanged and 0 otherwise. */
s32 ssl2_partial_read(Ssl *ssl, s64 function_code, s32 bytes_read) {
    if (ssl->init_num == 0 && bytes_read >= 3) {
        u8 *message = ssl->init_buf[1];
        if (message[0] == 0) {
            ERR_put_error(0x14, function_code, ssl2_error_reason((message[1] << 8) | message[2]), 0, 0);
        }
    }
    if (bytes_read < 0) {
        return bytes_read;
    }
    ssl->init_num += bytes_read;
    return 0;
}
