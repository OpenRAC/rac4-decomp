#include "common.h"

/* Sets bit 4 of the moby byte at +0xBE. */
void func_L01_00490900(u8 *moby) {
    moby[0xBE] |= 4;
}
