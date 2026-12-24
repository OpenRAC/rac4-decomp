#include "common.h"

/* The address 0x5B0 bytes into the block at 0xAC. */
u8 *func_L01_0050A2C0(u8 *object) {
    return *(u8 **)(object + 0xAC) + 0x5B0;
}
