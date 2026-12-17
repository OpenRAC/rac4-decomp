/* cflags: -O2 -G8 */
#include "common.h"

typedef struct {
    u8 pad0[0x13];
    u8 f13;
    u8 pad14[0x2C - 0x14];
    u8 f2C;
} Struct_0021DFF0;

typedef struct {
    u8 pad0[0x64];
    f32 f64;
    u8 pad68[0x7C - 0x68];
    s16 f7C;
} Inner_444170;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Inner_444170 *fAC;
    u8 padB0[0xE];
    u8 fBE;
} Arg_444170;

extern Struct_0021DFF0 *D_0021DFF0;
extern s32 D_00221960;
typedef struct CallbackNode CallbackNode;
extern CallbackNode *D_0022251C;
extern void func_L41_00444F20(void *);

void func_004F76A0(Arg_444170 *);
s32 func_L41_004443E8(Arg_444170 *, Inner_444170 *);
void func_004E3900(s32, s32, s32);
void func_0058F6D0(s32, s32, Arg_444170 *);
void func_00502250(Arg_444170 *, s32, s32);
void func_L41_00444F00(Arg_444170 *);
s32 func_004E3B20(s32, s32, s32, s32);
void func_L41_00444890(Arg_444170 *);
void func_004C4650(CallbackNode **, void (*)(void *), void *);
s32 func_005145D8(Arg_444170 *, s32, s32);

static inline s32 set_be_flag(Arg_444170 *s0) {
    u8 v = s0->fBE;
    if ((v ^ 1) & 1) {
        s0->fBE = v | 1;
        return 1;
    }
    return 0;
}

void func_L41_00444170(Arg_444170 *s0) {
    Inner_444170 *s1 = s0->fAC;
    if (s0->f20 == 0) {
        if (D_0021DFF0->f13 == 0) {
            D_00221960 = 0;
            func_004F76A0(s0);
            return;
        }
        if (func_L41_004443E8(s0, s1) == 0) return;
    }
    s1->f7C = 0xA;
    switch (s0->f20) {
        case 1:
            break;
        case 2:
            if (set_be_flag(s0)) {
                func_0058F6D0(2, 0, s0);
            }
            s1->f64 += 1.0f / 120.0f;
            if (s1->f64 >= 1.0f) {
                s1->f64 = 1.0f;
                func_00502250(s0, 4, -1);
            }
            func_004C4650(&D_0022251C, func_L41_00444F20, s0);
            func_005145D8(s0, 0x12, (s1->f7C == 0xA) ? -1 : s1->f7C);
            break;
        case 3:
            if (set_be_flag(s0)) {
                if (D_0021DFF0->f2C != 0) {
                    func_004E3900(0x2F6C, 0x64D, 2);
                }
                func_0058F6D0(3, 0, s0);
            }
            s1->f64 -= 0.0058333334f;
            if (s1->f64 <= 0.0f) {
                s1->f64 = 0.0f;
                func_00502250(s0, 1, -1);
                func_L41_00444F00(s0);
                if (D_0021DFF0->f2C != 0) {
                    func_004E3B20(0x29AF, 0x326, 0x258, 2);
                }
            } else {
                func_L41_00444890(s0);
            }
            if (s0->f20 != 1) {
                func_004C4650(&D_0022251C, func_L41_00444F20, s0);
                func_005145D8(s0, 0x12, (s1->f7C == 0xA) ? -1 : s1->f7C);
            }
            break;
        case 4:
            func_L41_00444890(s0);
            func_004C4650(&D_0022251C, func_L41_00444F20, s0);
            func_005145D8(s0, 0x12, (s1->f7C == 0xA) ? -1 : s1->f7C);
            break;
    }
}
