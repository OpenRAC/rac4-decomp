#include "common.h"
#include "names/levels.h"

// Write bytes 2, 1, 0 of +0x8 to out[0..2] (when given) and return 3.

typedef struct SslCipher {
    char _p0[0x8];
    s64 id;
} SslCipher;

/* Writes the low three bytes of the cipher id to `out` when given and returns 3. */
s32 ssl23_put_cipher(SslCipher *cipher, u8 *out) {
    s64 id;

    if (out != 0) {
        id = cipher->id;
        out[0] = id >> 16;
        out[1] = id >> 8;
        out[2] = id;
    }
    return 3;
}
