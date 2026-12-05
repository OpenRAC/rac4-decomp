/* cflags: @sn114 -O1 */
/* Not matching yet. BYTES 4/60 (4 words differ).
 * Differing instruction offsets include 0x10, 0x14, 0x18, 0x24.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_00533AC0 nonmatching/pal/l00_multiplayer_menu/func_L00_00533AC0.c --diff
 */
#include "common.h"

/* Compare the bytes in two buffers, returning the first difference. */
s32 func_L00_00533AC0(const u8 *left, const u8 *right, s32 count)
{
    s32 remaining = count - 1;
    if (count != 0) {
        do {
            s32 a = *left;
            s32 b = *right;
            if (b == a) {
                remaining--;
                left++;
                right++;
            } else {
                return a - b;
            }
        } while (remaining != -1);
    }
    return 0;
}
