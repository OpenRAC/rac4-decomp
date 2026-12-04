/* cflags: @ee296 -Os -G0 -fno-gcse -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * BYTES 50/192 (21 word differs). Compacts the list and clears the old count slot. The branch and loop
 * scheduling differ. Improves the prior 74/192 result.
 * Both PAL relocations match. D_0019E200 maps to 0019E280 in PAL main, corroborated by 01F060F4. The clear
 * uses the original count. For a count of 100 that is the scalar at +0x250.
 * Run python3 tools/check_func.py --version pal func_01F06034__pal
 * nonmatching/pal/net/func_01F06034.c --diff.
 */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xc0];
    s32 fC0[0x64];
    s32 f250;
    char _p254[0x4];
    s32 f258;
};

void func_01F0C090(char *, s32);
extern char D_0019E200[];

s32 func_01F06034__pal(Type1 *arg0, s32 arg1) {
    s32 n;
    s32 i;
    s32 m;

    if (arg0->f250 >= 0x65) {
        func_01F0C090(D_0019E200, 0x273);
    }
    n = arg0->f258;
    if (arg1 < n) {
        if (arg0->fC0[arg1] == 0) {
            return 0;
        }
        for (i = arg1; i < n - 1; i++) {
            arg0->fC0[i] = arg0->fC0[i + 1];
        }
        m = arg0->f258;
        arg0->f258 = m - 1;
        *(s32 *)((u8 *)arg0 + 0xC0 + m * (s32)sizeof(s32)) = 0;
        return 1;
    }
    return 0;
}
