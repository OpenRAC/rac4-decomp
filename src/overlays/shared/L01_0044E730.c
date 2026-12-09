#include "common.h"

#include "vu0.h"

extern void func_L01_00446848(vu0_q, vu0_q, s32, s32, f32, f32, f32, f32, f32, f32);

// Calls func_L01_00446848 twice: first with the incoming pair, then with saved copies of that pair and a second parameter set.
void func_L01_0044E730(vu0_q arg0, vu0_q arg1) {
    vu0_q s0;
    vu0_q s1;

    s0 = arg0;
    s1 = arg1;
    func_L01_00446848(arg0, arg1, 0x19, 0x80061827, 2.0f, 2.0f, 3.0f, 1.0f, 1.09f, 1.01f);
    func_L01_00446848(s0, s1, 0x28, 0x7F20557F, 2.0f, 1.2f, 5.0f, 1.0f, 1.025f, 1.015f);
}
