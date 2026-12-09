/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_004BEE70. */
typedef void *(*MenuAllocate)(u32);
typedef void *(*MenuResize)(void *, u32, u32);
typedef void (*MenuRelease)(void *);

extern MenuAllocate D_L00_00498E9C __attribute__((section(".data")));
extern MenuRelease D_L00_00498EA0 __attribute__((section(".data")));
extern MenuAllocate D_L00_00498EA4 __attribute__((section(".data")));
extern MenuResize D_L00_00498EA8[];
extern MenuRelease D_L00_00498EAC __attribute__((section(".data")));

void func_L00_004FB170(MenuAllocate allocate, MenuResize resize, MenuRelease release)
{
    if (allocate == NULL || resize == NULL || release == NULL) {
        return;
    }
    D_L00_00498EA4 = allocate;
    D_L00_00498EA8[0] = resize;
    D_L00_00498EAC = release;
    D_L00_00498E9C = allocate;
    D_L00_00498EA0 = release;
}
