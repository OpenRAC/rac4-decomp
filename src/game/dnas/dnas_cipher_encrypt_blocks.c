/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 alg_encrypt_update_checked(void *, void *, void *, void *, void *, void *, void *, void *);

/* Encrypt blocks of eight bytes; return zero or an error on failure or short output. */
s32 dnas_cipher_encrypt_blocks(s32 context, s32 input, s32 output, s32 blocks) {
    s32 produced;
    s32 bytes;
    s32 status;

    do {
        bytes = blocks * 16;
        status = alg_encrypt_update_checked((void *)context, (void *)output, &produced, (void *)bytes, (void *)input, (void *)bytes, 0, 0);
        if (status != 0) {
            break;
        }
        if (produced != bytes) {
            status = -2;
        }
    } while (0);
    return status;
}
