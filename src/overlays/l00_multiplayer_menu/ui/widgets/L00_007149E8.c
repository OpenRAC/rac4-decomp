#include "common.h"

/* Returns whether the value differs from the previous one. */
s32 func_L00_007149E8(void *spinner) {
    return *(u32*)((u8*)spinner + 0x60) != *(u32*)((u8*)spinner + 0x64);
}
