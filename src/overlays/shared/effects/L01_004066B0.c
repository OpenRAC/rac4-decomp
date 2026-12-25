#include "common.h"

extern void func_L01_00446848(s32, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Spawns the ring of a shot's impact at a point with a turn, using a fixed color and fixed
   growth values. */
void func_L01_004066B0(s32 position, s32 turn) {
    func_L01_00446848(position, turn, 12, 0x7F3070FF, 2.0f, 1.0f, 0.7f, 1.01f, 1.1f, 0.991f);
}
