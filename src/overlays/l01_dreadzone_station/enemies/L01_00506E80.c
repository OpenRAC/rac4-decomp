#include "common.h"

/* The address 0x438 bytes into the block at 0xAC. */
u8 *func_L01_00506E80(u8 *object) {
    return *(u8 **)(object + 0xAC) + 0x438;
}
