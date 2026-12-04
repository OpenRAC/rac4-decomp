/* cflags: -mno-split-addresses */
#include "common.h"

extern s32 D_L01_00223C4C;
extern void func_L01_00421C08(u8 *, s32, s32, f32, f32, f32, f32);

/* Forward the object's state block with the fixed drawing parameters. */
void func_L01_00421BB8(u8 *state)
{
    func_L01_00421C08(state + 0x10, 0x42, D_L01_00223C4C * 5, 1.0f, 0.0f, 0.0f, 0.9f);
}
