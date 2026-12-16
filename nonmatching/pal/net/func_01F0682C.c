/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/* PAL SCES_532.85 near miss. SIZE ours 364 / disc 348. BYTES 70/364 including the unmatched tail.
 * First differing words at +0x7C, +0x84, +0x90, +0x104.
 * Review compiler profile and instruction selection.
 * Reproduce with python3 tools/check_func.py --version pal func_01F0682C__pal nonmatching/pal/net/func_01F0682C.c --diff
 */
#include "common.h"
extern s8 *D_0016E6D0;
extern char D_0019E3E0[], D_0019E3F0[];
extern s8 *func_0011A700(s8 *, s32);
extern u32 func_0011AB04(s8 *);
extern s32 func_01EEDE74(u8 *, s32, s32, ...);
extern void func_01F0C090(char *, s32);

u32 func_01F0682C__pal(s8 *src, u8 *dst, u32 size) {
    u32 count, len, i;
    if (!src || !dst)
        func_01F0C090(D_0019E3E0, 0x35);
    count = 0;
    len = func_0011AB04(src);
    i = 0;
    if (len >= size)
        func_01F0C090(D_0019E3E0, 0x3B);
    while (count < size && i < len && src[i]) {
        if (func_0011A700(D_0016E6D0, src[i]))
            count += func_01EEDE74(dst + count, size - count, (s32)D_0019E3F0, src[i]);
        else
            dst[count++] = src[i];
        if (count >= size)
            func_01F0C090(D_0019E3E0, 0x4A);
        i++;
    }
    dst[count] = 0;
    return count;
}
