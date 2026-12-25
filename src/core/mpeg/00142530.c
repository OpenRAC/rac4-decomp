#include "common.h"

/* Remembers the arena's current pointer as the mark. */
void func_00142530(u8 *arena) {
    *(s32 *)(arena + 0xC) = *(s32 *)(arena + 8);
}
