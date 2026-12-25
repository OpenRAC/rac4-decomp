#include "common.h"
/* Asks the arm to close by setting its close request. */
void func_L04_003FF000(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xAC) + 136) = 1;
}
