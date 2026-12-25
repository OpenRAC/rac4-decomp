/* cflags: -mvu0-use-vf0-vf2 -fno-gcse -fno-rerun-cse-after-loop */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} Moby;

typedef struct {
    u8 pad0[0x74];
    s32 anim;
    u8 pad78[0x1F4 - 0x78];
    Moby *moby;
    u8 pad1F8[0x204 - 0x1F8];
    s32 f204;
    u8 pad208[4];
    s32 f20C;
} Hero;

extern Hero scripted_scene;
s32 D_00222920 = 0;
extern s32 D_00222B20;
extern void func_L01_0052FC68(s32, s32, vu0_q, s32);
extern void func_L01_00441588(Moby *, vu0_q, s32, s32, u32, u32, f32, f32, f32);
extern void func_L01_00550A08(void *, s32, void *, s32, s32, s32, s32, s32);

/* Effects that follow the hero's current animation: a burst at a point one unit above the hero's
 * moby for two of the animations, and an effect on the other ones. The second burst reads a copy of the point. */
void func_L01_0052FE20(void) {
    Hero *hero = &scripted_scene;
    Moby *moby;
    s32 held;
    s32 other;
    vu0_q point, target;

    moby = hero->moby;
    {
        vu0_q xy = vu0_xy_const(0, 0);
        vu0_q zw = vu0_z_const(0x3F800000);

        point = vu0_add_xyz(vu0_join(xy, zw), moby->pos);
    }
    held = hero->f204;
    other = hero->f20C;
    target = point;
    if (hero->anim == 0x46A) {
        func_L01_0052FC68(held, 0, point, 0x28);
    }
    if (hero->anim == 0x492) {
        func_L01_00441588(moby, target, 0, -1, 0x84804030, 0x84804030, -1.5f, 1.0f, 1.25f);
    }
    if ((u32)(hero->anim - 0x673) < 0x45) {
        func_L01_00550A08(&D_00222B20, other, &D_00222920, 0, 10, 20, 0x7F7F2000, 1);
    }
}
