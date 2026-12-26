/* cflags: @ee296 -O2 -G0 */
/* Donor: src/overlays/l00_multiplayer_menu/dnas/dnas_menu_block_exit.c at 3e23bca0. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef s32 (*Action)(u32, u32, u32, s32, const void *);
extern Action dnas_mp_menu_block_entry_ops[];
extern s32 alg_mask_nibbles(u32);

/* Applies the selected operations to a local block. */
s32 dnas_block_entry_mp_menu(u32 source, u32 destination, u32 offset, u32 mode, s32 count, const void *payload) {
    s32 i;
    s32 actions = alg_mask_nibbles(mode);
    s32 length = (u32)actions >> 28;

    for (i = 0; i < length; ++i) {
        dnas_mp_menu_block_entry_ops[(actions >> (i * 4)) & 15](source, destination, offset, count, payload);
    }
    return 0;
}
