/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F7A20 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u32 dnas_make_schedule_code(s32);
extern s32 (*dnas_encrypt_step_functions[])(s32, s32, s32, s32, s32);

/* Runs the encryption schedule over a block: `dnas_make_schedule_code` turns k2 into a schedule code (steps in the top 4 bits, one transform number per nibble), then each step calls its transform from the table `dnas_encrypt_step_functions` (dnas_encrypt_step0 to 7).
 * Parameters: a0 start, a1 end, a2 the base for the key table offsets, a3 the k2 value, a4 and a5 the key table entry. Returns 0. */
s32 dnas_encrypt_run_schedule(s32 start, s32 limit, s32 block_base, s32 k2, s32 skip_count, s32 skip_list) {
    s32 i;
    u32 code = dnas_make_schedule_code(k2);
    s32 steps = code >> 28;

    for (i = 0; i < steps; i++) {
        dnas_encrypt_step_functions[((s32)code >> (i * 4)) & 0xF](start, limit, block_base, skip_count, skip_list);
    }
    return 0;
}
