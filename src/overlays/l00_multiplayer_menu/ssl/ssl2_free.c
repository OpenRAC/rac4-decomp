/* cflags: @ee29 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void crypto_free(s32);
extern void libc_memset(s32, s32, s32);

/* Frees the SSLv2 state and its two buffers, clearing the block first, and nulls the pointer. */
void ssl2_free(u8 *ssl) {
    s32 *state = *(s32 **)(ssl + 0x50);

    if (state[0x30 / 4] != 0) {
        crypto_free(state[0x30 / 4]);
    }
    if (state[0x34 / 4] != 0) {
        crypto_free(state[0x34 / 4]);
    }
    libc_memset((s32)state, 0, 0x130);
    crypto_free((s32)state);
    *(s32 *)(ssl + 0x50) = 0;
}
