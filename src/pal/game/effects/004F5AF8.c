#include "common.h"
#include "names/pal/game.h"

typedef int u128 __attribute__((mode(TI)));

extern f32 D_0022203C;
extern s32 D_00222030;
extern s32 D_00222010__pal;
extern f32 D_00222034;
extern f32 D_00222038;
extern s32 D_00221318;

extern void func_004F5960(u8 *obj, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern void func_0046D258(u8 *obj, s32 flag, void *out);
extern f32 func_00454328(f32, f32);
extern f32 math_sin(f32);
extern void func_00449A28(void *, void (*)(void *), void *);
extern void func_004F5920(void *);

/* Prepares the glow of a scene object: takes a point from the object, pulses a color's alpha and
   queues a callback to draw it. */
void func_004F5AF8(u8 *moby)
{
    u128 glow_position;
    f32 wave;

    *(u16 *)(moby + 0x34) |= 0x10;
    func_004F5960(moby, 0x38, 0x88, 0x40, 0x80, 0x18, 0x40, 0x18, 0x64);
    func_0046D258(moby, *(s16 *)(moby + 0xBC) == 10, &glow_position);
    D_0022203C = func_00454328(D_0022203C, 0.080285154f);
    wave = math_sin(D_0022203C);
    *(u128 *)&D_00222010__pal = glow_position;
    D_00222034 = 0.04f;
    D_00222038 = 0.07f;
    D_00222030 = (((s32)((wave * 0.5f + 0.5f) * 13.0f) + 0x17) << 24) | 0xC0;
    func_00449A28(&D_00221318, func_004F5920, moby);
}
