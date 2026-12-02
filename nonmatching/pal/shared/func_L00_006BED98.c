/* Not matching yet: SIZE 56/52. The source uses aligned 128-bit transfers.
 * The compiler materializes a zero quadword in a register. Retail uses $zero
 * directly and orders the stores differently.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_006BED98 nonmatching/pal/shared/func_L00_006BED98.c --diff
 */

#include "common.h"

typedef int Type1 __attribute__((mode(TI)));

/* Clear selected state words and aligned 16-byte fields. */
void func_L00_006BED98(void *arg0) {
    u8 *p = arg0;

    *(u32 *)(p + 0x1B0) = 0;
    *(u32 *)(p + 0x1780) = 0;
    *(u32 *)(p + 0x1784) = 0;
    *(Type1 *)(p + 0x140) = 0;
    *(Type1 *)(p + 0x130) = 0;
    *(Type1 *)(p + 0x150) = 0;
    *(Type1 *)(p + 0x160) = 0;
    *(Type1 *)(p + 0x170) = 0;
    *(Type1 *)(p + 0x1A0) = 0;
    *(Type1 *)(p + 0xC0) = 0;
    *(u32 *)(p + 0x17A4) = 0;
    *(u32 *)(p + 0x1B8) = 0;
}
