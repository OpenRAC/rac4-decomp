/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { u8 *buf; s32 len; } Req;
s32 ber_decode_integer_fixed(s32, Req *);
/* Decodes a 2-byte big-endian integer into *out. Returns 0 or the decoder error. */
s32 ber_decode_u16(s32 input, u16 *out) {
    Req request;
    u8 bytes[2];
    s32 error;
    request.buf = bytes;
    request.len = 2;
    error = ber_decode_integer_fixed(input, &request);
    if (error == 0) {
        *out = (bytes[0] << 8) | bytes[1];
    }
    return error;
}
