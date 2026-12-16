/* cflags: -O2 -G8 */
#include "common.h"

typedef struct {
    u8 pad0[4];
    f32 f4;
    f32 f8;
    f32 fC;
    u8 pad10[8];
    s16 f18;
} Inner_400E20;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Inner_400E20 *fAC;
} Arg_400E20;

void func_L06_00401038(void);
f32 func_L06_004012F8(Arg_400E20 *);
s32 func_005CF0E0(Arg_400E20 *, s32);
s32 func_005CF748(s32, s32, Arg_400E20 *);
void func_005CF2A0(s32);
void func_0053F5E0(f32 *, f32 *, f32, f32, f32, f32);
void func_L06_00401350(Arg_400E20 *, f32);
void func_L06_004013F0(Arg_400E20 *);
void func_0053C1C8(Arg_400E20 *, s32, s32);

void func_L06_00400E20(Arg_400E20 *arg0) {
    Inner_400E20 *s0;
    if (arg0->fAC == NULL) {
        return;
    }
    if (arg0->f20 == 0) {
        func_L06_00401038();
    }
    s0 = arg0->fAC;
    switch (arg0->f20) {
        case 1: {
            f32 f0 = func_L06_004012F8(arg0);
            s0->f8 = f0;
            if (s0->f4 != f0) {
                if (s0->f18 != -1 && func_005CF0E0(arg0, s0->f18) == 0) {
                    s0->f18 = -1;
                }
                if (s0->f18 == -1) {
                    s0->f18 = func_005CF748(0, 4, arg0);
                }
            } else {
                if (s0->f18 != -1) {
                    func_005CF2A0(s0->f18);
                    s0->f18 = -1;
                }
            }
            func_0053F5E0(&s0->f4, &s0->fC, s0->f8, 0.01f, 0.01f, 0.05f);
            func_L06_00401350(arg0, s0->f4);
            func_L06_004013F0(arg0);
            break;
        }
        case 2:
            func_0053F5E0(&s0->f4, &s0->fC, s0->f8, 0.01f, 0.01f, 0.05f);
            func_L06_00401350(arg0, s0->f4);
            func_L06_004013F0(arg0);
            if (s0->f4 <= s0->f8) {
                func_0053C1C8(arg0, 3, -1);
            }
            break;
        case 3:
            func_L06_004013F0(arg0);
            break;
        case 4:
            func_0053F5E0(&s0->f4, &s0->fC, s0->f8, 0.01f, 0.01f, 0.05f);
            func_L06_00401350(arg0, s0->f4);
            func_L06_004013F0(arg0);
            if (s0->f4 >= s0->f8) {
                func_0053C1C8(arg0, 5, -1);
            }
            break;
        case 5:
            break;
    }
}
