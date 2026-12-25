/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *func_0046B930(s32, s32);
extern f32 func_00472690(void);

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

/* Spawns an effect object with its position, velocity, colour and size and seeds its random table; most other arguments are not read. Returns the object, or 0. */
u8 *func_L01_00463790(u128 *pos, u128 *vel, u128 *color, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                      f32 f0, f32 f1, f32 f2, f32 f3, f32 size, s32 s0, s32 s1, u8 flag)
{
    u8 *obj;
    u8 *vars;

    obj = func_0046B930(0x2457, 0x80);
    if (obj != 0) {
        vars = *(u8 **)(obj + 0xAC);
        *(u128 *)(obj + 0x10) = *pos;
        *(u8 *)(obj + 0x30) = 0xFF;
        *(s16 *)(obj + 0x32) = 0xFF;
        *(u8 *)(obj + 0x20) = 0;
        *(s32 *)(vars + 0x24) = 0x69;
        *(f32 *)(vars + 0x28) = 2.0f;
        *(s32 *)(vars + 0x2C) = 0x1E;
        *(s32 *)(vars + 0x20) = 0;
        D_00221824 = 0;
        D_00221828 = 0;
        *(s16 *)(vars + 0x3E) = 0x50;
        *(f32 *)(vars + 0x30) = 1.0f;
        D_00221820 = 0.25f;
        *(u128 *)(vars + 0x10) = *vel;
        *(s16 *)(vars + 0x3C) = 0x14;
        D_00221834 = 1.0f;
        D_00221838 = 1.0f;
        *(u128 *)vars = *color;
        D_00223C10 = D_0022183C;
        *(s32 *)(vars + 0x34) = -1;
        *(f32 *)(vars + 0x38) = size;
        *(u8 *)(obj + 0x67) = flag;
        D_00223C14 = func_00472690();
        D_00223C18 = func_00472690();
        D_00223C1C = func_00472690();
        D_00223C20 = func_00472690();
        D_00223C24 = func_00472690();
        D_00223C28 = func_00472690();
        D_00223C2C = func_00472690();
        D_00223C30 = func_00472690();
        D_00223C34 = func_00472690();
        D_00223C38 = func_00472690();
        D_00223C3C = func_00472690();
        D_00223C40 = func_00472690();
    }
    return obj;
}
