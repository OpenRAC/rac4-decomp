#include "common.h"

/* Clears the byte at +5 of the moby's variables; probably turns the hero size effect off. */
void func_L01_004E5C10(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x5) = 0;
}
