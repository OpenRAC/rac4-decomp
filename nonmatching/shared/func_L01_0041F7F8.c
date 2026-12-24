/* Not matching yet: BYTES 8/336 (tools/try_func.py func_L01_0041F7F8 --diff). Not part of the build. */
/* cflags: -fno-opt-stack */
typedef int u128 __attribute__((mode(TI)));

extern u8 *func_0046B930(s32, s32);
extern f32 func_00472690(void);

f32 D_002210E0 = 0.0f;
s32 D_002210E4 = 0;
s32 D_002210E8 = 0;
f32 D_002210F4 = 0.0f;
f32 D_002210F8 = 0.0f;
s32 D_002210FC = 0;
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

// Spawns an effect object with its position, velocity and colour and seeds its random table.
u8 *func_L01_0041F7F8(u128 *pos, u128 *vel, u128 *color)
{
    u8 *obj;
    u8 *vars;

    obj = func_0046B930(0x1888, 0x80);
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
        D_002210E4 = 0;
        D_002210E8 = 0;
        *(s32 *)(vars + 0x30) = 0x50;
        *(f32 *)(vars + 0x34) = 1.0f;
        D_002210E0 = 1.0f;
        *(u128 *)(vars + 0x10) = *vel;
        *(s32 *)(vars + 0x3C) = 0x14;
        D_002210F8 = 1.0f;
        D_002210F4 = 1.0f;
        *(u128 *)vars = *color;
        D_00223B4C = D_002210FC;
        *(s32 *)(vars + 0x38) = -1;
        D_00223B50 = func_00472690();
        D_00223B54 = func_00472690();
        D_00223B58 = func_00472690();
        D_00223B5C = func_00472690();
        D_00223B60 = func_00472690();
        D_00223B64 = func_00472690();
        D_00223B68 = func_00472690();
        D_00223B6C = func_00472690();
        D_00223B70 = func_00472690();
        D_00223B74 = func_00472690();
        D_00223B78 = func_00472690();
        D_00223B7C = func_00472690();
    }
    return obj;
}
