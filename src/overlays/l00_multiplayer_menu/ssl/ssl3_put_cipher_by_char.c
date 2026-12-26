/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[8];
    long id;
} SslCipher;

/* Write the two byte wire code of cipher to out when it is an SSL 3 one. Return 2, the size of
 * the code, or 0 for a cipher of another version. */
s32 ssl3_put_cipher_by_char(SslCipher *cipher, u8 *out) {
    long id;

    if (out != 0) {
        id = cipher->id;
        if ((id & 0xFF000000) != 0x3000000) {
            return 0;
        }
        out[0] = (u8)(id >> 8);
        out[1] = (u8)id;
    }
    return 2;
}
