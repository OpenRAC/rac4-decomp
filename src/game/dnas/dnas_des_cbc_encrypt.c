/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
s32 dnas_init_des_cbc_encrypt(s32, s32, s32 *);
s32 dnas_encrypt_update(s32, s32, s32, s32);
s32 dnas_finish_encrypt_resident(s32);
/* Runs a whole cipher operation: sets up a context with b and d, processes e bytes (probably)
   between a and c, and finishes it. Returns 0, or -1 on failure. */
s32 dnas_des_cbc_encrypt(s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 context;
    if (dnas_init_des_cbc_encrypt(b, d, &context) != 0 || dnas_encrypt_update(context, a, c, e) != 0) {
        return -1;
    }
    return dnas_finish_encrypt_resident(context) == 0 ? 0 : -1;
}
