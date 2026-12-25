/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
#include "names/game.h"
/* Decrypts d bytes (probably) from c into a with the DES key `key`: sets up a context, processes the
   data and finishes it. Returns 0, or -1 on failure. */
s32 func_003F7180(void *output, const void *key, u32 c, u32 d) {
    Request *context;
    if (func_003F6B90(key, &context) != 0 || func_003F7090(context, output, c, d) != 0) {
        return -1;
    }
    return dnas_finish_decrypt(context) == 0 ? 0 : -1;
}
