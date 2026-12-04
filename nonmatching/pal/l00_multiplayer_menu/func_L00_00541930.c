/* cflags: @ee29 -O2 -G0 */
/* PAL SCES_532.85. BYTES 37/248 (16 words). Arithmetic association and header-store scheduling differ.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_00541930 nonmatching/pal/l00_multiplayer_menu/func_L00_00541930.c --diff
 */
#include "common.h"

extern s32 func_0011AB04(const char *);
extern void *func_0011A370(void *, const void *, unsigned int);

s32 func_L00_00541930(u8 *dst, s32 *required, s32 capacity,
                      const char *first, const u8 *second, s32 second_len)
{
    s32 first_len = func_0011AB04(first);
    s32 payload = (second_len + 8) + first_len;
    s32 total = payload + 2;
    u8 *tail;

    *required = total;
    if (capacity < total) {
        return 1;
    }
    dst[0] = 0x30;
    dst[1] = payload;
    dst[2] = 0x30;
    dst[3] = payload - 4 - second_len;
    dst[4] = 6;
    dst[5] = first_len;
    dst[1] = payload;
    func_0011A370(dst + 6, first, first_len);

    tail = dst + (first_len + 6);
    tail[0] = 5;
    tail[1] = 0;
    tail[2] = 4;
    tail[3] = second_len;
    func_0011A370(tail + 4, second, second_len);
    return 0;
}
