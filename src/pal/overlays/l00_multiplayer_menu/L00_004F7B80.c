/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern s32 D_004667F8[];
extern void *func_0011A518(void *destination, s32 value, u32 count);

/* Reset the menu dispatch state and its installed callbacks. */
void func_L00_004F7B80(void)
{
    func_0011A518(D_004667F8, 0, 0xE8);
}
