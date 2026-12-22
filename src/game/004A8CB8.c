#include "common.h"

typedef struct {
    u8 pad0[0x68];
    f32 f68;
    u8 pad6C[0xB8 - 0x6C];
} Player_4A8CB8;

extern s32 D_0021EDD4;
extern u32 D_0021EDD8;
extern s32 D_00221650;
extern u8 D_00308108[];
extern s32 func_00505B20(void);
extern s32 func_004A86E0(void);
extern s32 func_004A1A60(s32 *, s32);
extern s32 func_00498270(s32, s32, s64, s32, s32);
extern s32 func_00496B88(s32);
extern void func_00504F68(s32, s32);
extern void func_00505238(s32, s32);

static inline s32 func_004A8CB8_low(void) {
    return D_0021EDD8 < 2;
}

void func_004A8CB8(void) {
    s32 a = func_00505B20();
    s32 b = func_004A86E0();

    if (b) {
        s32 c;
        s64 flag;
        func_00504F68(func_004A1A60(&D_00221650, 0x2F), 1);
        c = func_004A1A60(&D_00221650, 0x2F);
        flag = 0;
        if (D_0021EDD4 == 0) {
            flag = func_004A8CB8_low();
        }
        func_00505238(c, func_00498270(a, b, flag, 0, 1));
        if (func_00496B88(a) == 4) {
            ((Player_4A8CB8 *)(a * 0xB8 + (s32)D_00308108))->f68 = 5.0f;
        }
    } else {
        func_00504F68(func_004A1A60(&D_00221650, 0x2F), 0);
    }
}
