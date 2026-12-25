#include "common.h"

/* Transfer callback that sets the command state to 5. */
void func_L00_00775E00(s32 u0, s32 u1, s32 u2, u8 *command) {
    *(s32 *)(command + 0x1C) = 5;
}
