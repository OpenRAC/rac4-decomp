/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* PAL donor: src/overlays/l00_multiplayer_menu/dnas/dnas_menu_block_exit.c at 3e23bca0. */

typedef s32 (*Action)(u32, u32, u32, s32, const void *);
extern Action dnas_exit_operations[];
extern s32 alg_mask_nibbles(u32);

/* Runs the exit (re-encrypting) steps chosen by `selector` over the block, in order, and returns 0. */
s32 dnas_block_exit_mp_menu(u32 start, u32 end, u32 base, u32 selector, s32 skip_count, const void *skip_list) {
    s32 i;
    s32 steps = alg_mask_nibbles(selector);
    s32 step_count = (u32)steps >> 28;

    for (i = 0; i < step_count; ++i) {
        dnas_exit_operations[(steps >> (i * 4)) & 15](start, end, base, skip_count, skip_list);
    }
    return 0;
}
