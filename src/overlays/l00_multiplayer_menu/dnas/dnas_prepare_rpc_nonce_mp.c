/* cflags: @ee296 -O2 -G0 -Wa,-G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern u8 dnas_nonce_xor_key[];
s32 dnas_random_mp(void);
/* Fills the 16-byte buffer with random bytes and XORs each with a fixed 16-byte table. */
void dnas_prepare_rpc_nonce_mp(u8 *nonce) {
    s32 i;
    s32 j;
    for (i = 0; i < 16; i++) {
        nonce[i] = (u32)((f32)dnas_random_mp() / 2147483520.0f * 256.0f);
    }
    for (j = 0; j < 16; j++) {
        nonce[j] ^= dnas_nonce_xor_key[j];
    }
}
