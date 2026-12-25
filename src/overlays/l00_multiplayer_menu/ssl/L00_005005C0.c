#include "common.h"

/* Stores the context's certificate verification callback and its argument. */
void func_L00_005005C0(u8 *ctx, s32 callback, s32 arg) {
    *(s32 *)(ctx + 0x98) = callback;
    *(s32 *)(ctx + 0x9C) = arg;
}
