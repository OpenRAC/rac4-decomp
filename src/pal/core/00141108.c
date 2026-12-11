/* cflags: @ee29 -O2 -G0 */
#include "pal/ipu_control.h"

void func_00141108(void *arg0)
{
    if (PAL_IPU_CAN_DISPATCH()) {
        func_0013EAE0(arg0);
    }
}
