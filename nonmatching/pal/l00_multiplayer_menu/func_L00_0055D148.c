/* cflags: @ee296 -O2 -G0 */
/* Not matching yet. BYTES 38/92 (13 words differ).
 * Differing instruction offsets include 0x0, 0x4, 0x8, 0xC and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_0055D148 nonmatching/pal/l00_multiplayer_menu/func_L00_0055D148.c --diff
 */
#include "common.h"

extern s32 func_003F8688(void *data, void *first, void *second, u32 blocks);
extern s32 func_L00_0055C250(void *data, void *first, void *output, void *second, u32 blocks);

/* Choose the in-place or separate-output block operation. */
s32 func_L00_0055D148(u8 *first, u32 length, void *data, void *output)
{
    u32 blocks = length >> 4;
    if (data == output) {
        func_003F8688(output, first, first + 0x10, blocks);
    } else {
        func_L00_0055C250(data, first, output, first + 0x10, blocks);
    }
    return 0;
}
