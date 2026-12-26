/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 crypto_block_cipher_method[];

/* Stores the address `crypto_block_cipher_method` in *arg0 and returns 0.
 * Parameter arg0 receives the pointer. */
s32 crypto_get_block_cipher_method(void **out) {
    *out = crypto_block_cipher_method;
    return 0;
}
