#include "common.h"

/* Sets the arena's current pointer back to the mark, freeing everything allocated after it. */
void func_00142540(u8 *arena) {
    *(s32 *)(arena + 8) = *(s32 *)(arena + 0xC);
}
