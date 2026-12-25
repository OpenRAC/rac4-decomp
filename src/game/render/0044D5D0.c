#include "common.h"
#include "names/game_data.h"

typedef struct {
    u8 f0;
    u8 f1[0x0F];
    s32 f10;
    u8 f14[0x2C];
    s64 f40;
} Type1;

extern Type1 gs_state_cache;
extern s32 func_0045EB60(s32, s32);
extern s64 func_0045EC28(s32);
extern void func_004E7990(s32, s64, s32);

/* Looks up a texture value from two numbers and sets the texture register when it differs from
   the cached one. */
void func_0044D5D0(s32 arg0, s32 arg1, s32 arg2)
{
    s64 tex0;
    if (gs_state_cache.f0 == 0) {
        tex0 = func_0045EC28(func_0045EB60(arg1, arg2));
        func_004E7990(6, tex0, 0);
        return;
    }
    tex0 = func_0045EC28(func_0045EB60(arg1, arg2));
    if (gs_state_cache.f40 != tex0) {
        gs_state_cache.f40 = tex0;
        func_004E7990(6, tex0, 1);
        gs_state_cache.f10 = 0x7C;
    }
}
