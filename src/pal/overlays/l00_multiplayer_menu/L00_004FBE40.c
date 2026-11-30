/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_dispatch.h"

extern s32 func_L00_004FE768(void);
extern s32 func_L00_004FDF10(void);

s32 func_L00_004FBE40(void)
{
    s32 count = func_L00_004FE768();

    return count + func_L00_004FDF10();
}

PalMenuDispatchRecord *func_L00_004FBE70(u32 index)
{
    u32 count = func_L00_004FE768();

    if (index < count) {
        return func_L00_004FE770(index);
    }
    return func_L00_004FDF18__pal(index - count);
}
