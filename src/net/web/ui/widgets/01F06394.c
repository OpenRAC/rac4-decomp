#include "common.h"

/* Stores a value at +0x280. */
void func_01F06394(void *list, s32 value) {
    *(s32 *)((u8 *)list + 640) = value;
}
