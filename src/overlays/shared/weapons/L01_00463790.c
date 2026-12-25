/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/game.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *moby_spawn(s32, s32);
extern f32 rand_angle(void);

f32 D_00221820 = 0.25f;
s32 D_00221824 = 0;
s32 D_00221828 = 0;
f32 D_00221834 = 3.0f;
f32 D_00221838 = 1.0f;
s32 D_0022183C = 0xF;
extern s32 D_00223C10;
extern f32 D_00223C14;
extern f32 D_00223C18;
extern f32 D_00223C1C;
extern f32 D_00223C20;
extern f32 D_00223C24;
extern f32 D_00223C28;
extern f32 D_00223C2C;
extern f32 D_00223C30;
extern f32 D_00223C34;
extern f32 D_00223C38;
extern f32 D_00223C3C;
extern f32 D_00223C40;

u8 *func_L01_00463790(u128 *pos, u128 *vel, u128 *color, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f0, f32 f1, f32 f2, f32 f3, f32 size, s32 s0, s32 s1, u8 flag) STACK_ARGS;

/* Spawns a blast moby (class 0x2457) at a position with velocity, color and size, resets the
   blast globals and picks 12 random angles; most other arguments are not read. Returns the moby
   or 0. */
u8 *func_L01_00463790(u128 *position, u128 *velocity, u128 *color, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                      f32 f0, f32 f1, f32 f2, f32 f3, f32 size, s32 s0, s32 s1, u8 flag)
{
    u8 *moby;
    u8 *pvars;

    moby = moby_spawn(0x2457, 0x80);
    if (moby != 0) {
        pvars = *(u8 **)(moby + 0xAC);
        *(u128 *)(moby + 0x10) = *position;
        *(u8 *)(moby + 0x30) = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        *(u8 *)(moby + 0x20) = 0;
        *(s32 *)(pvars + 0x24) = 0x69;
        *(f32 *)(pvars + 0x28) = 2.0f;
        *(s32 *)(pvars + 0x2C) = 0x1E;
        *(s32 *)(pvars + 0x20) = 0;
        D_00221824 = 0;
        D_00221828 = 0;
        *(s16 *)(pvars + 0x3E) = 0x50;
        *(f32 *)(pvars + 0x30) = 1.0f;
        D_00221820 = 0.25f;
        *(u128 *)(pvars + 0x10) = *velocity;
        *(s16 *)(pvars + 0x3C) = 0x14;
        D_00221834 = 1.0f;
        D_00221838 = 1.0f;
        *(u128 *)pvars = *color;
        D_00223C10 = D_0022183C;
        *(s32 *)(pvars + 0x34) = -1;
        *(f32 *)(pvars + 0x38) = size;
        *(u8 *)(moby + 0x67) = flag;
        D_00223C14 = rand_angle();
        D_00223C18 = rand_angle();
        D_00223C1C = rand_angle();
        D_00223C20 = rand_angle();
        D_00223C24 = rand_angle();
        D_00223C28 = rand_angle();
        D_00223C2C = rand_angle();
        D_00223C30 = rand_angle();
        D_00223C34 = rand_angle();
        D_00223C38 = rand_angle();
        D_00223C3C = rand_angle();
        D_00223C40 = rand_angle();
    }
    return moby;
}
