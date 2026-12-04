#include "common.h"

typedef struct {
    u8 pad[0x158];
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 pad3;
} Slot;

extern s32 func_004ABF78(void);
extern void func_00497780(void *, s32);
extern Slot D_00308C80[];

void func_004ABDF8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (func_004ABF78() == 0) {
        D_00308C80[arg0].a = arg1;
        D_00308C80[arg0].b = arg2;
        D_00308C80[arg0].c = arg3;
        D_00308C80[arg0].d = arg4;
        D_00308C80[arg0].e = arg5;
        func_00497780(&D_00308C80[arg0], 3);
    }
}
