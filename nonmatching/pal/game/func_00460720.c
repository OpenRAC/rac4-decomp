/* PAL SCES_532.85 near miss. BYTES 0/108 after relocation masking. Link unverified.
 * The fixed limit is a literal. The D_000C2900 binding and .sdata placement remain unproven.
 * Reproduce with python3 tools/check_func.py --version pal func_00460720 nonmatching/pal/game/func_00460720.c --diff
 */
#include "common.h"

extern s32 D_0021DE98;
extern u8 D_000C2900[];
enum { limit = 0xC2500 };
extern s32 func_0011EF60(s32);

s32 D_0021EF94 = 0;

void func_00460720(void)
{
    s32 skip = 0;
    s32 test;
    if (D_0021DE98 == 0 || D_0021DE98 >= 40) {
        skip = 1;
    }
    if (skip != 0) {
        test = 1;
    } else {
        test = 0;
    }
    if (test == 0 && limit - 1 < (s32)D_000C2900) {
        D_0021EF94 = func_0011EF60(limit);
    }
}
