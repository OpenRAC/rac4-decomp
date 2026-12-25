#include "common.h"

s32 func_003FDBA8__pal(void *p) {
    extern void D_003FDBC0(void);
    *(u32*)((u8*)p + 8) = (u32)&D_003FDBC0;
    return 0;
}
