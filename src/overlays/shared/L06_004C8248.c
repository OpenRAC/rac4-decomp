#include "common.h"

typedef struct {
    u8 _p0[0x70];
    s32 f70;
    s32 f74[5];
    u8 _p88[0x8C - 0x88];
    s16 f8C;
    s16 f8E;
} Vars_4C8248;

typedef struct {
    u8 _p0[0xAC];
    Vars_4C8248 *fAC;
} Moby_4C8248;

Moby_4C8248 *D_00222028 = 0;

extern void func_L06_005304C8(Moby_4C8248 *);
extern void func_L06_0053C1C8(void *object, s32 state, s32 animation);

void func_L06_004C8248(Moby_4C8248 *arg0) {
    Vars_4C8248 *v;
    s32 *p;
    s32 i;

    D_00222028 = arg0;
    v = *(Vars_4C8248 **)((u8 *)arg0 + 0xAC);
    if (v->f8C != -1) {
        v->f8E = v->f8C * 60.0f;
    }
    if (v->f74[0] == 0) {
        p = v->f74;
        for (i = 4; i >= 0; i--) {
            *p++ = v->f70;
        }
    }
    func_L06_005304C8(arg0);
    func_L06_0053C1C8(arg0, 1, -1);
}
