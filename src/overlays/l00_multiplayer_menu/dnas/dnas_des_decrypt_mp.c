/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
#include "names/levels.h"
/* Decrypts a buffer with a single key: sets up a context, processes c bytes and finishes.
   Returns 0 or -1. */
s32 dnas_des_decrypt_mp(void *a, const void *b, u32 c, u32 d) {
    Request *h;
    if (dnas_init_des_decrypt_mp(b, &h) != 0 || dnas_decrypt_blocks_mp(h, a, c, d) != 0) {
        return -1;
    }
    return dnas_finish_decrypt_mp(h) == 0 ? 0 : -1;
}
