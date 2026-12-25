/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D13F8. */
#include "common.h"
#include "names/pal/game.h"

extern s32 alg_decrypt_update_checked(void *, void *, void *, void *, void *, void *, void *, void *);

/* Decrypts block_count blocks of 16 bytes from input to output with the context `context`. Returns 0, the cipher's
   error, or -2 when it did not write all of them. */
s32 dnas_decrypt_blocks(s32 context, s32 input, s32 output, s32 block_count) {
    s32 written;
    s32 size;
    s32 result;

    do {
        size = block_count * 16;
        result = alg_decrypt_update_checked((void *)context, (void *)output, &written, (void *)size, (void *)input, (void *)size, 0, 0);
        if (result != 0) {
            break;
        }
        if (written != size) {
            result = -2;
        }
    } while (0);
    return result;
}
