#include "common.h"

/* Sets the word at 0x260 to 0x200. */
void func_L00_0072A938(u8 *object) {
    *(s32 *)(object + 0x260) = 0x200;
}
