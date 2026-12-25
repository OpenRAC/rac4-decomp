#include "common.h"

#include "vu0.h"
#include "names/levels.h"

extern void func_L01_00446848(vu0_q, vu0_q, s32, s32, f32, f32, f32, f32, f32, f32);

// Calls func_L01_00446848 twice: first with the incoming pair, then with saved copies of that pair and a second parameter set.
void ring_effect_spawn_pair(vu0_q position, vu0_q direction) {
    vu0_q position_copy;
    vu0_q direction_copy;

    position_copy = position;
    direction_copy = direction;
    func_L01_00446848(position, direction, 0x19, 0x80061827, 2.0f, 2.0f, 3.0f, 1.0f, 1.09f, 1.01f);
    func_L01_00446848(position_copy, direction_copy, 0x28, 0x7F20557F, 2.0f, 1.2f, 5.0f, 1.0f, 1.025f, 1.015f);
}
