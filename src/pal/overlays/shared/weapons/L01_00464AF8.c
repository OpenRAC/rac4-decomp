/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *func_0046C1F0(s32, s32);
extern f32 func_00472F70(void);

f32 D_L01_002218D0 = 0.25f;
s32 D_L01_002218D4 = 0;
s32 D_L01_002218D8 = 0;
f32 D_L01_002218E4 = 3.0f;
f32 D_L01_002218E8 = 1.0f;
s32 D_L01_002218EC = 0xF;
extern s32 D_L01_00223D10;
extern f32 D_L01_00223D14;
extern f32 D_L01_00223D18;
extern f32 D_L01_00223D1C;
extern f32 D_L01_00223D20;
extern f32 D_L01_00223D24;
extern f32 D_L01_00223D28;
extern f32 D_L01_00223D2C;
extern f32 D_L01_00223D30;
extern f32 D_L01_00223D34;
extern f32 D_L01_00223D38;
extern f32 D_L01_00223D3C;
extern f32 D_L01_00223D40;

u8 *func_L01_00464AF8(u128 *pos, u128 *vel, u128 *color, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f0, f32 f1, f32 f2, f32 f3, f32 size, s32 s0, s32 s1, u8 flag) STACK_ARGS;

/* Spawns a blast moby (class 0x2457) at a position with velocity, color and size, resets the
   blast globals and picks 12 random angles; most other arguments are not read. Returns the moby
   or 0. */
u8 *func_L01_00464AF8(u128 *position, u128 *velocity, u128 *color, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                      f32 f0, f32 f1, f32 f2, f32 f3, f32 size, s32 s0, s32 s1, u8 flag)
{
    u8 *moby;
    u8 *pvars;

    moby = func_0046C1F0(0x2457, 0x80);
    if (moby != 0) {
        pvars = *(u8 **)(moby + 0xAC);
        *(u128 *)(moby + 0x10) = *position;
        *(u8 *)(moby + 0x30) = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        *(u8 *)(moby + 0x20) = 0;
        *(s32 *)(pvars + 0x24) = 0x57;
        *(f32 *)(pvars + 0x28) = 2.0f;
        *(s32 *)(pvars + 0x2C) = 0x19;
        *(s32 *)(pvars + 0x20) = 0;
        D_L01_002218D4 = 0;
        D_L01_002218D8 = 0;
        *(s16 *)(pvars + 0x3E) = 0x50;
        *(f32 *)(pvars + 0x30) = 1.0f;
        D_L01_002218D0 = 0.25f;
        *(u128 *)(pvars + 0x10) = *velocity;
        *(s16 *)(pvars + 0x3C) = 0x11;
        D_L01_002218E4 = 1.0f;
        D_L01_002218E8 = 1.0f;
        *(u128 *)pvars = *color;
        D_L01_00223D10 = (D_L01_002218EC * 5 + 2) / 6;
        *(s32 *)(pvars + 0x34) = -1;
        *(f32 *)(pvars + 0x38) = size;
        *(u8 *)(moby + 0x67) = flag;
        D_L01_00223D14 = func_00472F70();
        D_L01_00223D18 = func_00472F70();
        D_L01_00223D1C = func_00472F70();
        D_L01_00223D20 = func_00472F70();
        D_L01_00223D24 = func_00472F70();
        D_L01_00223D28 = func_00472F70();
        D_L01_00223D2C = func_00472F70();
        D_L01_00223D30 = func_00472F70();
        D_L01_00223D34 = func_00472F70();
        D_L01_00223D38 = func_00472F70();
        D_L01_00223D3C = func_00472F70();
        D_L01_00223D40 = func_00472F70();
    }
    return moby;
}
