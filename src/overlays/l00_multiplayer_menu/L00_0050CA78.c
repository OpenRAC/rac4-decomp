/* cflags: @ee296 -O2 -G0 */
#include "common.h"
extern u64 D_0049E688;
s32 func_L00_0050CA78(void) {
    D_0049E688 = D_0049E688 * 0x5851F42D4C957F2DULL + 1;
    return (D_0049E688 >> 32) & 0x7FFFFFFF;
}
