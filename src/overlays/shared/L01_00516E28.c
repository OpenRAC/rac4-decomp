#include "common.h"

extern u8 *func_00516F88(void);

/* Returns 1 when the moby given by func_00516F88 is in state 3. */
s32 func_L01_00516E28(void) {
    return (*(u8 *)(func_00516F88() + 0x20) ^ 3) == 0;
}
