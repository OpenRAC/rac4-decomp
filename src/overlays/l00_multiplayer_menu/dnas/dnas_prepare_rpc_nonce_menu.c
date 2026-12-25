/* cflags: @ee296 -O2 -G0 -Wa,-G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern u8 dnas_nonce_mask[];
s32 dnas_random_menu(void);
/* Fills 16 bytes with random values and XORs them with the fixed table at `dnas_nonce_mask`. */
void dnas_prepare_rpc_nonce_menu(u8 *nonce) {
    s32 i;
    s32 j;
    for (i = 0; i < 16; i++) {
        nonce[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
    for (j = 0; j < 16; j++) {
        nonce[j] ^= dnas_nonce_mask[j];
    }
}
