/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern char crypto_block_cipher_method[];

s32 crypto_get_block_cipher_method(char **out)
{
    *out = crypto_block_cipher_method;
    return 0;
}
