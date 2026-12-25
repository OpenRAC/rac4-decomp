#include "common.h"
/* Sets the byte at +5 of the moby's variables; probably turns the hero size effect on. */
void func_L01_004E5C20(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xAC) + 5) = 1;
}
