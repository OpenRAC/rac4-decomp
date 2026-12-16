/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_003FEF38();

void func_003FF280__pal(u8 *dst, s32 arg)
{
    func_003FEF38(dst, arg);
    func_003FEF38(dst + 0x80, arg, arg);
    func_003FEF38(dst + 0x100, arg, arg);
}
