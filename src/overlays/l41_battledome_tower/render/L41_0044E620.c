/* cflags: -mno-split-addresses */
#include "common.h"
typedef int u128 __attribute__((mode(TI)));
extern u8 D_002225A8[];
extern s32 func_004D4480(u8 *, s32, f32, f32);
extern void func_L41_0044DFC8(void *, f32);
/* Draws the drop beam's disc with the current timer value as fade, when its sphere is visible. */
void func_L41_0044E620(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    if (vars != 0 && func_004D4480(D_002225A8, (s32)(vars + 0x20), (f32)*(s16 *)(moby + 0x32), (f32)*(f32 *)(vars + 0x4) * 2.0f) != -1) {
        func_L41_0044DFC8(moby, *(f32 *)(vars + 0));
    }
}
