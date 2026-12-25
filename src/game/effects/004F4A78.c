/* cflags: */
/* C from the PAL source 004F5AF8.c) (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"

typedef int u128 __attribute__((mode(TI)));

extern f32 D_00221F3C;
extern s32 D_00221F30;
extern s32 D_00221F10;
extern f32 D_00221F34;
extern f32 D_00221F38;
extern s32 D_00221218;

extern void func_004F48F8(u8 *obj, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern void moby_joint_world_position(u8 *obj, s32 flag, void *out);
extern f32 angle_add(f32, f32);
extern f32 math_sin(f32);
extern void callback_list_append(void *, void (*)(void *), void *);
extern void func_004F48B8(void *);

/* Prepares the glow of a scene object: takes a point from the object, pulses a color's alpha and
   queues a callback to draw it. */
void func_004F4A78(u8 *moby)
{
    u128 glow_position;
    f32 wave;

    *(u16 *)(moby + 0x34) |= 0x10;
    func_004F48F8(moby, 0x38, 0x88, 0x40, 0x80, 0x18, 0x40, 0x18, 0x64);
    moby_joint_world_position(moby, *(s16 *)(moby + 0xBC) == 10, &glow_position);
    D_00221F3C = angle_add(D_00221F3C, 0.06690429f);
    wave = math_sin(D_00221F3C);
    *(u128 *)&D_00221F10 = glow_position;
    D_00221F34 = 0.04f;
    D_00221F38 = 0.07f;
    D_00221F30 = (((s32)((wave * 0.5f + 0.5f) * 13.0f) + 0x17) << 24) | 0xC0;
    callback_list_append(&D_00221218, func_004F48B8, moby);
}
