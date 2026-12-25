#include "common.h"
extern void func_L01_00446848(s32, s32, s32, s32, f32, f32, f32, f32, f32, f32);
/* Spawns a ring effect of 25 units at the given place and orientation with fixed color and
   sizes. */
void func_L01_004C9248(s32 pos, s32 rotation) {
    func_L01_00446848(pos, rotation, 25, 0x80061827, 2.0f, 2.0f, 3.0f, 1.0f, 1.09f, 1.01f);
}
