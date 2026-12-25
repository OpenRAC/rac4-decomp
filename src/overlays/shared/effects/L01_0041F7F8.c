/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/game.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *moby_spawn(s32, s32);
extern f32 rand_angle(void);

f32 D_002210E0 = 1.0f;
s32 D_002210E4 = 0;
s32 D_002210E8 = 0;
f32 D_002210F4 = 3.0f;
f32 D_002210F8 = 1.0f;
s32 D_002210FC = 0xF;
extern s32 D_00223B4C;
extern f32 D_00223B50;
extern f32 D_00223B54;
extern f32 D_00223B58;
extern f32 D_00223B5C;
extern f32 D_00223B60;
extern f32 D_00223B64;
extern f32 D_00223B68;
extern f32 D_00223B6C;
extern f32 D_00223B70;
extern f32 D_00223B74;
extern f32 D_00223B78;
extern f32 D_00223B7C;

u8 *func_L01_0041F7F8(u128 *pos, u128 *vel, u128 *color, f32 f0, f32 f1, f32 f2, f32 f3, s32 a3, s32 a4, s32 a5, s32 a6,
                      s32 a7, s32 s0, s32 s1) STACK_ARGS;

/* Spawns an effect object with its position, velocity and colour and seeds its random table; the other arguments are not read. Returns the object, or 0. */
u8 *func_L01_0041F7F8(u128 *pos, u128 *vel, u128 *color, f32 f0, f32 f1, f32 f2, f32 f3, s32 a3, s32 a4, s32 a5, s32 a6,
                      s32 a7, s32 s0, s32 s1)
{
    u8 *moby;
    u8 *pvars;

    moby = moby_spawn(0x1888, 0x80);
    if (moby != 0) {
        pvars = *(u8 **)(moby + 0xAC);
        *(u128 *)(moby + 0x10) = *pos;
        *(u8 *)(moby + 0x30) = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        *(u8 *)(moby + 0x20) = 0;
        *(s32 *)(pvars + 0x24) = 0x69;
        *(f32 *)(pvars + 0x28) = 2.0f;
        *(s32 *)(pvars + 0x2C) = 0x1E;
        *(s32 *)(pvars + 0x20) = 0;
        D_002210E4 = 0;
        D_002210E8 = 0;
        *(s32 *)(pvars + 0x30) = 0x50;
        *(f32 *)(pvars + 0x34) = 1.0f;
        D_002210E0 = 1.0f;
        *(u128 *)(pvars + 0x10) = *vel;
        *(s32 *)(pvars + 0x3C) = 0x14;
        D_002210F4 = 1.0f;
        D_002210F8 = 1.0f;
        *(u128 *)pvars = *color;
        D_00223B4C = D_002210FC;
        *(s32 *)(pvars + 0x38) = -1;
        D_00223B50 = rand_angle();
        D_00223B54 = rand_angle();
        D_00223B58 = rand_angle();
        D_00223B5C = rand_angle();
        D_00223B60 = rand_angle();
        D_00223B64 = rand_angle();
        D_00223B68 = rand_angle();
        D_00223B6C = rand_angle();
        D_00223B70 = rand_angle();
        D_00223B74 = rand_angle();
        D_00223B78 = rand_angle();
        D_00223B7C = rand_angle();
    }
    return moby;
}
