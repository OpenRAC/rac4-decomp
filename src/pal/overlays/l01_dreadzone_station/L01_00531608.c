/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} Moby;

typedef struct {
    u8 pad00[0x74];
    s32 frame;
    u8 pad78[0x1F0 - 0x78];
    Moby *owner;
} Arena;

extern Arena D_0023F700;
extern s32 D_00222B9C;
extern u8 D_00222C20[1];
extern void func_L01_0052E698(void);
extern void func_00449A28(void *, void (*)(), s32);
extern void func_L01_00555640(u8 *, vu0_q, vu0_q, f32, f32, f32, s32, s32, s32, s32, s32);

/* Runs the smoke of the scene: a puff each frame for a third of a second. */
void func_L01_00531608(void) {
    Arena *arena = &D_0023F700;

    if (arena->frame < 0x4D1) {
        func_00449A28(&D_00222B9C, func_L01_0052E698, 0);
    }
    if ((u32)arena->frame - 0x495 < 0x14U) {
        vu0_q offset = vu0_xy_const(0xBF000000, 0xBF8CCCCD);
        vu0_q spread;

        offset = vu0_join(offset, vu0_z_const(0x3FB33333));
        spread = vu0_xy_const(0x3D23D70A, 0x3D23D70A);
        spread = vu0_join(spread, vu0_z_const(0x3D23D70A));
        func_L01_00555640(D_00222C20,
                          vu0_add_xyz(arena->owner->pos, offset),
                          spread,
                          0.05f, 0.020000001f, 0.0f, 8, 12, 25, 0xFF1010, 0);
    }
}
