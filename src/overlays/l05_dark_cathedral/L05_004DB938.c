#include "common.h"

/* The address 0x458 bytes into the block at 0xAC. */
u8 *func_L05_004DB938(u8 *object) {
    return *(u8 **)(object + 0xAC) + 0x458;
}
