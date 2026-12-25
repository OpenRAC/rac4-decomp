#include "common.h"

extern void func_L00_00621580(f32, f32);

/* Moves a moby with a step of 1/6 while turning it to the given yaw; the moby and goal are
   passed on in the registers they arrived in. */
void func_L01_0046A2F0(f32 yaw) {
    func_L00_00621580(0.200000018f, yaw);
}
