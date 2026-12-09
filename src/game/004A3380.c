/* cflags: @divpad */
#include "common.h"

extern s32 D_307B30[];
extern s32 D_307B4C[];
extern f32 func_00475710(f32, f32, f32);
extern s32 func_00497768(s32 *pending, s32 *level, s32 max_level);
extern void func_0049DF30(s32 param_a, s32 param_b, s32 source);
extern void func_0049DFA8(s32 mode, s32 index);
extern void func_0049DFF8(s32 player, s32 index);
extern s32 func_00505410(u32 id, f32 amount);

/* Update the timer state in D_307B4C and clear bit 1 of D_307B30[9] when the state is 2. */
void func_004A3380(void) {
    f32 temp_f20;
    s32 temp_v0;

    temp_v0 = func_00497768(D_307B4C, D_307B4C + 1, 0x19);
    if (temp_v0 == 1) {
        func_0049DF30(4, 0, 0xE0002);
    }
    temp_f20 = (f32) D_307B4C[1] / 25.0f;
    func_00505410(0xE0002, func_00475710(temp_f20, 0.8f, 1.0f));
    if (temp_f20 > 0.0f) {
        func_0049DFA8(4, 0);
    } else {
        func_0049DFF8(4, 0);
    }
    if (temp_v0 == 2) {
        D_307B30[9] &= ~2;
    }
}
