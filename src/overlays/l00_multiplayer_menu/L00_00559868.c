/* cflags: @ee296 -O2 -G0 */
#include "common.h"
extern u64 D_004A8250;
s32 func_L00_00559868(void) {
    D_004A8250 = D_004A8250 * 0x5851F42D4C957F2DULL + 1;
    return (D_004A8250 >> 32) & 0x7FFFFFFF;
}
