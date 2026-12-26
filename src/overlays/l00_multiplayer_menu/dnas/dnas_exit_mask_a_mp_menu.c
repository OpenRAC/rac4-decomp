/* cflags: @ee296 @eeas -O2 -G0 */
/* Donor: src/pal/overlays/l00_multiplayer_menu/dnas/dnas_menu_block_exit.c at 6ba03d15, func_L00_004F98B8. */
#include "common.h"
#include "names/levels.h"

extern s32 alg_id_not_in_list(s32 offset, s32 count, s32 *offsets);

/* Transforms the words in the range except those at excluded offsets. */
s32 dnas_exit_mask_a_mp_menu(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets) {
    while (cursor < end) {
        if (alg_id_not_in_list(cursor - base, skipCount, skipOffsets) > 0) {
            *(u32 *)cursor ^= 0x09F8ED17;
        }
        cursor += sizeof(u32);
    }
    return 0;
}
