/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss. BYTES 7/68 (7 words differ).
 * First differing words at +0x0, +0x4, +0xC, +0x20.
 * Use the PAL format strings and variadic declaration. The remaining difference is the stack layout. No unused local buffer is retained.
 * Reproduce with python3 tools/check_func.py --version pal func_001480B0__pal nonmatching/pal/core/func_001480B0.c --diff
 */
#include "common.h"
extern s32 func_0011D5D8(const char *, ...);
extern const char D_001A0090[], D_001A00A0[];
s32 func_001480B0__pal(s32 flag) {
    func_0011D5D8(D_001A0090);
    if (flag)
        func_0011D5D8(D_001A00A0);
    return 0;
}
