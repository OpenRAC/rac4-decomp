/* cflags: @ee296 @eeas -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"

extern s32 D_L00_00498D80;
extern s32 D_L00_00498D74;
extern s32 D_L00_00498D7C;
extern s32 func_00126BF0(s32);
extern void func_L00_00566770(s32);
extern void func_L00_00566790(s32);

/* Select the callback according to the semaphore poll. */
void func_L00_004F5870(void)
{
    if (func_00126BF0(D_L00_00498D80) < 0) {
        func_L00_00566770(D_L00_00498D74);
    } else {
        func_L00_00566790(D_L00_00498D7C);
    }
}
