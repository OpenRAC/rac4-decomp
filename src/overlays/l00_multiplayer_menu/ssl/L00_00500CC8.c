#include "common.h"

/* Stores the context's message callback and its argument. */
void func_L00_00500CC8(u8 *ctx, s32 callback, s32 arg) {
    *(s32 *)(ctx + 0xC4) = callback;
    *(s32 *)(ctx + 0xC8) = arg;
}
