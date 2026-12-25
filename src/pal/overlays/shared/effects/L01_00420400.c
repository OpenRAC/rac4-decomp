/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *func_0046C1F0(s32, s32);
extern f32 func_00472F70(void);

f32 D_L01_00221190 = 1.0f;
s32 D_L01_00221194 = 0;
s32 D_L01_00221198 = 0;
f32 D_L01_002211A4 = 3.0f;
f32 D_L01_002211A8 = 1.0f;
s32 D_L01_002211AC = 0xF;
extern s32 D_L01_00223C4C;
extern f32 D_L01_00223C50;
extern f32 D_L01_00223C54;
extern f32 D_L01_00223C58;
extern f32 D_L01_00223C5C;
extern f32 D_L01_00223C60;
extern f32 D_L01_00223C64;
extern f32 D_L01_00223C68;
extern f32 D_L01_00223C6C;
extern f32 D_L01_00223C70;
extern f32 D_L01_00223C74;
extern f32 D_L01_00223C78;
extern f32 D_L01_00223C7C;

u8 *func_L01_00420400(u128 *pos, u128 *vel, u128 *color, f32 f0, f32 f1, f32 f2, f32 f3, s32 a3, s32 a4, s32 a5, s32 a6,
                      s32 a7, s32 s0, s32 s1) STACK_ARGS;

/* Spawns an effect object with its position, velocity and colour and seeds its random table; the other arguments are not read. Returns the object, or 0. */
u8 *func_L01_00420400(u128 *pos, u128 *vel, u128 *color, f32 f0, f32 f1, f32 f2, f32 f3, s32 a3, s32 a4, s32 a5, s32 a6,
                      s32 a7, s32 s0, s32 s1)
{
    u8 *moby;
    u8 *pvars;

    moby = func_0046C1F0(0x1888, 0x80);
    if (moby != 0) {
        pvars = *(u8 **)(moby + 0xAC);
        *(u128 *)(moby + 0x10) = *pos;
        *(u8 *)(moby + 0x30) = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        *(u8 *)(moby + 0x20) = 0;
        *(s32 *)(pvars + 0x24) = 0x57;
        *(f32 *)(pvars + 0x28) = 2.0f;
        *(s32 *)(pvars + 0x2C) = 0x19;
        *(s32 *)(pvars + 0x20) = 0;
        D_L01_00221194 = 0;
        D_L01_00221198 = 0;
        *(s32 *)(pvars + 0x30) = 0x50;
        *(f32 *)(pvars + 0x34) = 1.0f;
        D_L01_00221190 = 1.0f;
        *(u128 *)(pvars + 0x10) = *vel;
        *(s32 *)(pvars + 0x3C) = 0x11;
        D_L01_002211A4 = 1.0f;
        D_L01_002211A8 = 1.0f;
        *(u128 *)pvars = *color;
        D_L01_00223C4C = (D_L01_002211AC * 5 + 2) / 6;
        *(s32 *)(pvars + 0x38) = -1;
        D_L01_00223C50 = func_00472F70();
        D_L01_00223C54 = func_00472F70();
        D_L01_00223C58 = func_00472F70();
        D_L01_00223C5C = func_00472F70();
        D_L01_00223C60 = func_00472F70();
        D_L01_00223C64 = func_00472F70();
        D_L01_00223C68 = func_00472F70();
        D_L01_00223C6C = func_00472F70();
        D_L01_00223C70 = func_00472F70();
        D_L01_00223C74 = func_00472F70();
        D_L01_00223C78 = func_00472F70();
        D_L01_00223C7C = func_00472F70();
    }
    return moby;
}
