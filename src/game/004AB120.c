#include "common.h"

typedef struct S4AB120 {
    s32 unk0;
    u8 pad4[0x154];
    s32 unk158;
    u8 pad15C[0x14];
} S4AB120;

extern S4AB120 D_00308B80[];

s64 func_004AB120(s32 arg0) {
    s64 ret = 0;
    s32 t;

    if (D_00308B80[arg0].unk158 != -1) {
        s32 v = D_00308B80[arg0].unk0;
        if (v != 7) {
            ret = (t = v != 8);
        }
    }
    return ret;
}
