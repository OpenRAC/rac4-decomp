#include "common.h"

extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern void func_L00_00709AC8();
extern char D_00220B90[];
extern char D_00220BA0[];
extern s32 D_003F41F0[];

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0xF];
    char f1B[0x185];
} Type1;

// Formats a message (one of two formats by arg3) into a stack record and submits it.
void func_L00_0070E748(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Type1 rec;

    rec.f0 = D_003F41F0[0];
    rec.f4 = 1;
    rec.f8 = arg0;
    if (arg3 != 0) {
        func_0011D920(rec.f1B, D_00220B90, arg1, arg2, arg4);
    } else {
        func_0011D920(rec.f1B, D_00220BA0, arg1, arg2, arg4);
    }
    func_L00_00709AC8(&rec);
}
