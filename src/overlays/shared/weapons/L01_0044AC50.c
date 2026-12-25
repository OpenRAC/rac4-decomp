#include "common.h"

extern s32 func_L00_006CE468(s32);
extern void func_004E8DD0(f32, void *, void *, s32, s32, s32);

/* Draws the marker where the launcher's throw will land, if there is one and the owner passes
   func_L00_006CE468. */
void func_L01_0044AC50(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    if (vars != 0 && *(s32 *)(vars + 0x24) != 0 && func_L00_006CE468(*(s32 *)(vars + 0x30)) != 0) {
        func_004E8DD0(1.0f, vars, vars + 0x10, 0, 1, 0);
    }
}
