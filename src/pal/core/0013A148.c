/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern s32 D_00167C80[];
extern s32 func_00126BD0(s32 semaphore);

void func_0013A148__pal(void *argument)
{
    func_00126BD0(D_00167C80[0]);
}
