/* cflags: @ee296 -O2 -G0 -Wa,-G0 */
#include "pal/l00_random.h"
#include "pal/menu_record_mask.h"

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

void func_L00_0050C438(u8 *buffer)
{
    fill_random_block(buffer, func_L00_0050CF78, MENU_RECORD_BANK_FIRST);
}

void func_L00_00559228(u8 *buffer)
{
    fill_random_block(buffer, func_L00_00559D68, MENU_RECORD_BANK_SECOND);
}
