/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 crypto_id_not_listed(s32, s32, s32);

/* Cycle eligible words left by one byte up to end using the base-relative
 * skip list. Return zero. */
s32 dnas_menu_exit_rotate_byte(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    while (word < end) {
        if (crypto_id_not_listed(word - base, count, skip) > 0) {
            *(u32 *)word = ((*(u32 *)word << 8) & 0xFFFFFF00) | ((*(u32 *)word >> 24) & 0xFF);
        }
        word += 4;
    }
    return 0;
}
