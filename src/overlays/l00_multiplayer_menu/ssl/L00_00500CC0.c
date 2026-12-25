#include "common.h"

/* Stores the context's info callback. */
void func_L00_00500CC0(void *ctx, s32 callback) {
    *(s32 *)((u8 *)ctx + 192) = callback;
}
