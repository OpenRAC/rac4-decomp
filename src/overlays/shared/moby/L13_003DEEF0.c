#include "common.h"

/* Clears the triggered bit (4) of the flags at +0xBE. */
void func_L13_003DEEF0(u8 *moby) {
    moby[0xBE] &= ~4;
}
