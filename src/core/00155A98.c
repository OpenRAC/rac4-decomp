/* cflags: @ee29 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp PAL's func_00192418. */
#include "common.h"

extern void func_00155A08(void *, s32);

void func_00155A98(void *a) {
    s32 x = func_00155670();
    s32 k = func_001556C8();
    func_00155A08(a, x - 0x21C + k * 0x3C);
}
