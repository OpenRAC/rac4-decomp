/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Donor: src/overlays/l00_multiplayer_menu/dnas/dnas_menu_exit_mask_b.c at 3e23bca0. */

extern s32 alg_id_not_in_list(s32, s32, s32);

/* XORs each word from word up to end with 0xA95128C3, except the offsets on the skip list. Returns
   0. */
s32 dnas_exit_mask_b_mp_menu(s32 word, s32 end, s32 block_base, s32 skip_count, s32 skip_list) {
    for (; word < end; word += 4) {
        if (alg_id_not_in_list(word - block_base, skip_count, skip_list) > 0) {
            *(s32 *)word = *(s32 *)word ^ 0xA95128C3;
        }
    }
    return 0;
}
