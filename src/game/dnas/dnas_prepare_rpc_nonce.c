/* cflags: @ee296 -O2 -G0 -Wa,-G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern u8 dnas_nonce_mask[];
s32 dnas_random(void);
/* Fills the 16 bytes at nonce with random values, then XORs them with the fixed mask `dnas_nonce_mask`. */
void dnas_prepare_rpc_nonce(u8 *nonce) {
    s32 i;
    s32 j;
    for (i = 0; i < 16; i++) {
        nonce[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
    for (j = 0; j < 16; j++) {
        nonce[j] ^= dnas_nonce_mask[j];
    }
}
