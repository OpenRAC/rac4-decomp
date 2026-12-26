/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* Stores 16 in size_out and returns 0; self is unused. */
s32 cipher_get_block_size_mp(void *self, s32 *size_out) {
    *size_out = 0x10;
    return 0;
}
