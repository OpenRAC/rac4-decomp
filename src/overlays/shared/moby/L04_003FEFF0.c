#include "common.h"

/* Asks the arm to open by clearing its close request. */
void func_L04_003FEFF0(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x88) = 0;
}
