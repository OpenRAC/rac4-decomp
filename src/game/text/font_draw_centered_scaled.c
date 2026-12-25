#include "common.h"
#include "names/game.h"

extern void func_00454A70(f32, f32, f32, f32, s32, void *, s32, s32, s32, u64, f32, f32);
/* Forward integer coordinates as floats with default rendering fields. */
void font_draw_centered_scaled(s32 x, s32 y, s32 color, void *text, s32 length, f32 scale)
{
    func_00454A70((f32)x, (f32)y, scale, scale, color, text, length, 1, 0, 0x80000000ULL, 0.0f, 0.0f);
}
