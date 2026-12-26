/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_init_rc6_encrypt_mp(void *, void *, s32, s32);

/* Pass output and data on with a size of 16 and the given length. Return the result. */
s32 dnas_init_rc6_encrypt_key16_mp(void *output, void *data, s32 length) {
    return dnas_init_rc6_encrypt_mp(output, data, 16, length);
}
