#include "common.h"

/* Sets the given bits in the flags word at +0x14 of a BIO. */
void func_L00_004F71F0(u8 *bio, u32 flags) {
    *(u32 *)(bio + 0x14) |= flags;
}
