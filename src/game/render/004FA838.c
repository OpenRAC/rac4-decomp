#include "common.h"
#include "names/game.h"

extern void vif_scale_texture_to_target(s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_004F7AC0(s32, s32, s32, s32);
extern s32 D_0021DEDC;
extern s32 D_0021DEF0;
extern s32 D_0021DEF4;

// Run `vif_scale_texture_to_target` twice with the sizes 0x40 and 0x80 / 0x80 and 0x100 over
// the D_0021DEDC, D_0021DEF4 and D_0021DEF0 values, then func_004F7AC0.
void func_004FA838(s32 param_a, s32 param_b) {
    vif_scale_texture_to_target(param_a, param_b, D_0021DEDC, 0x40, 0x40, D_0021DEF4, 0x80, 0x80);
    vif_scale_texture_to_target(param_a, param_b, D_0021DEF4, 0x80, 0x80, D_0021DEF0, 0x100, 0x100);
    func_004F7AC0(param_a, param_b, D_0021DEF0, D_0021DEF4);
}
