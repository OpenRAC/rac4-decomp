#include "common.h"

/* Sets the byte at +0x32E of the block in the second argument to 30. */
void func_L04_00497B08(s32 unused, u8 *pvars) {
    *(s8 *)(pvars + 0x32E) = 0x1E;
}
