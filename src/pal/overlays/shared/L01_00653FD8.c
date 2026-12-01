#include "common.h"

typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[4];
} Entry24;

extern s32 D_0021E8A4;
extern s32 D_0021E8A8;
extern s32 D_0021DFEC;
extern u8 D_00171E60[];
extern Entry24 D_003BD588[];
extern s32 func_L01_00653F88(s32);

f32 func_L01_00653FD8(f32 scale) {
    f32 mult = 1.0f;

    if (D_0021E8A4 == 0) {
        if ((D_0021E8A8 == 0 && (D_00171E60[0] == 0 || func_L01_00653F88(0) != 0))
            || (D_0021E8A4 == 0 && D_0021E8A8 == 1
                && (*(u16 *)D_00171E60 == 0 || func_L01_00653F88(0) != 0 || func_L01_00653F88(1) != 0))) {
            mult = 0.75f;
        }
    }
    return D_003BD588[D_0021DFEC].f1C * scale * mult;
}
