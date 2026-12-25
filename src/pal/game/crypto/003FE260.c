#include "common.h"

s32 func_003FE260__pal(void *p) {
    extern void D_003FE278(void);
    *(u32*)((u8*)p + 8) = (u32)&D_003FE278;
    return 0;
}
