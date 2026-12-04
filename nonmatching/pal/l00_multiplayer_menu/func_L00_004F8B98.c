/* cflags: @ee32-040921 -O2 -G0 */
/* PAL SCES_532.85 near miss.
 * BYTES 2/24 (2 words differ). The right key uses t7 instead of v1. The signed result conversion is in the return delay slot.
 * Compares 64-bit keys by returning the signed low word of their difference. No relocations.
 * Run python3 tools/check_func.py --version pal func_L00_004F8B98 nonmatching/pal/l00_multiplayer_menu/func_L00_004F8B98.c --diff.
 */
#include "common.h"

s32 func_L00_004F8B98(const u64 *left, const u64 *right)
{
    return (s32)(*left - *right);
}
