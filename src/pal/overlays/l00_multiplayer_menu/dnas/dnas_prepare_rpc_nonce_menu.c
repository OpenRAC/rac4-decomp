/* cflags: @ee296 -O2 -G0 -Wa,-G0 */
#include "pal/l00_random.h"
#include "pal/menu_record_mask.h"
#include "names/pal/levels.h"

static inline void fill_random_block(u8 *buffer, s32 (*next_value)(void), MenuRecordBank bank) {
    s32 i;
    s32 j;

    for (i = 0; i < 16; i++) {
        buffer[i] = random_byte_from(next_value());
    }
    for (j = 0; j < 16; j++) {
        buffer[j] ^= menu_record_mask_byte(bank, j);
    }
}

void dnas_prepare_rpc_nonce_menu(u8 *buffer)
{
    fill_random_block(buffer, func_L00_0050CF78, MENU_RECORD_BANK_FIRST);
}

/* Fills the 16-byte buffer with random bytes and XORs each with a fixed 16-byte table. */
void dnas_prepare_rpc_nonce_mp(u8 *buffer)
{
    fill_random_block(buffer, dnas_random_mp, MENU_RECORD_BANK_SECOND);
}
