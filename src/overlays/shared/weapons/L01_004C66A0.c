#include "common.h"

extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

/* Launches a thrown bomb: sets its position and velocity, its damage, whether it blows up on
   first contact and a timer of 100 frames, then puts it in state 3. */
void func_L01_004C66A0(u8 *moby, Vec4 *position, Vec4 *velocity, s32 explode_on_contact, f32 damage) {
    u8 *vars;

    *(Vec4 *)(moby + 0x10) = *position;
    vars = *(u8 **)(moby + 0xAC);
    *(Vec4 *)(vars + 0x10) = *velocity;
    *(f32 *)(vars + 0x4) = damage;
    *(s32 *)(vars + 0x0) = 0x64;
    *(s32 *)(vars + 0x8) = explode_on_contact;
    *(u16 *)(moby + 0x34) &= 0xFFF9;
    func_L01_00591BD8(moby, 3, -1);
}
