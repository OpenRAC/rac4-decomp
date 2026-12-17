/* cflags: -mno-split-addresses */
#include "pal/effect_0041B550.h"
extern s32 func_0041B500(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);

extern PalEffectQuad D_L01_00222B50;

/* Spawn an effect at *pos through func_0041B500 with fixed settings and the given colour. */
void func_L01_00483A90(PalEffectQuad *pos, s32 arg1, s32 color) {
    func_0041B500(*pos, 0, 5, 0, 5, 5, 0, 0, 0.4f, 0.0f, 0.0f, 0.0f,
                  0, 0, 0, 0, 0, 0, 0x800, 0, color, color, 0xFF7F40, 0xFF2000,
                  0xFF8F00, 0xFF6430, 0x7FFFA060, 0x28FF0000, 0xFF6430, 0, 0, 0,
                  D_L01_00222B50);
}
