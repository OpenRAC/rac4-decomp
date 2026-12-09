#include "common.h"

typedef struct {
    s32 f0;
    u8 pad4[0x10];
    s32 f14;
    s32 f18;
    u8 pad1C[0x38];
} Type1;

typedef struct {
    u8 pad0[0x25CC];
    s32 f25CC;
    u8 pad25D0[0x850];
    f32 f2E20;
} Type2;

extern void *func_00510BE8(s32 arg0);
extern s32 func_0053F550(void *object);
extern s32 D_0021EDC4;
extern s32 D_0021EDD4;
extern Type1 D_2F32B8[];

/* Checks whether the indexed target slot and object are eligible. */
s32 func_00497458(s32 arg0, s32 arg1) {
    Type1 *s0 = &D_2F32B8[arg0];
    Type2 *obj = func_00510BE8(arg0);
    s32 state;

    if (D_0021EDC4 != -2) {
        return 0;
    }
    if (arg1 == 0 || arg1 != s0->f18) {
        if (s0->f14 != 0) {
            return 0;
        }
        if (D_0021EDD4 != 1 && s0->f0 == 1 && obj != 0) {
            if (obj->f2E20 <= 0.0f) {
                return 0;
            }
            state = obj->f25CC;
            if (state == 0x39 || state == 0x68 || state == 0x6A || state == 0x76 ||
                state == 0x7A || state == 0x7B || state == 0x7E || state == 0x7F ||
                state == 0x94 || state == 0x99 || func_0053F550(obj) != 0) {
                return 0;
            }
        }
    }
    return 1;
}
