#include "common.h"

/* Returns the count divided by the limit. */
f32 func_L01_004C8A80(void *moby) {
    u32 vars=*(u32*)((u8*)moby+0xAC);return (f32)*(s32*)(vars+4)/(f32)*(s32*)vars;
}
