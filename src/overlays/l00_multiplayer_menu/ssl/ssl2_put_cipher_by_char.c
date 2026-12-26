/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[8];
    s64 id;
} SslCipher;

/* Writes the three key bytes of an SSLv2 record and returns the length 3, or 0 for another kind. */
s32 ssl2_put_cipher_by_char(SslCipher *record, u8 *out) {
    s64 key;
    u8 first, second;

    if (out != NULL) {
        key = record->id;
        if ((key & ((s64)0xFF00 << 16)) != 0x02000000) {
            return 0;
        }
        first = (u8)(key >> 16);
        second = (u8)(key >> 8);
        out[2] = (u8)key;
        out[1] = second;
        out[0] = first;
    }
    return 3;
}
