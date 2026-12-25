#include "common.h"

/* Returns whether the selection differs from the previous one. */
s32 func_L00_00713250(void *menu) {
    return *(u32*)((u8*)menu + 0x524) != *(u32*)((u8*)menu + 0x528);
}
