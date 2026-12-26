/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

/* Writes 0x10 to *size_out and returns 0. */
s32 rc6_decrypt_method_block_size(void *self, s32 *size_out) {
    *size_out = 0x10;
    return 0;
}
