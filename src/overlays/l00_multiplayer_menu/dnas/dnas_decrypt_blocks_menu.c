/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 alg_decrypt_update_checked_mp_menu(void *, void *, void *, void *, void *, void *, void *, void *);

/* Encrypt blocks of eight bytes from input to output with context. Return
 * zero or an error on failure or short output. */
s32 dnas_decrypt_blocks_menu(s32 context, s32 input, s32 output, s32 blocks) {
    s32 produced;
    s32 bytes;
    s32 status;

    do {
        bytes = blocks * 8;
        status = alg_decrypt_update_checked_mp_menu((void *)context, (void *)output, &produced, (void *)bytes, (void *)input, (void *)bytes, 0, 0);
        if (status != 0) {
            break;
        }
        if (produced != bytes) {
            status = -2;
        }
    } while (0);
    return status;
}
