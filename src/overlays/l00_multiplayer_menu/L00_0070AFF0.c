#include "common.h"

extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern void func_L00_00709AC8();
extern char D_004B7030[];
extern s32 D_003F3D5C[];

typedef struct {
    s8 pad[0x3C];
    s32 *f3C;
} Glob;
extern Glob *D_002233A4;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0xF];
    char f1B[0x185];
} Type1;

s32 D_00220A4C = 0;
s32 D_00220A50 = 0;
s32 D_00220A54 = 0;
s32 D_00220A58 = 0;
u8 D_00220A60 = 0;

void func_L00_0070AFF0(s32 arg0, s32 arg1) {
    Type1 rec;
    s32 *q;
    s32 v;
    s32 none = -1;
    s32 flag = D_00220A4C;
    s32 val = D_003F3D5C[0];
    s32 one = 1;

    rec.f8 = flag;
    rec.f0 = val;
    rec.f4 = one;
    q = D_002233A4->f3C;
    v = *q;
    func_0011D920(rec.f1B, D_004B7030, arg0, arg1, v, q + 1);
    func_L00_00709AC8(&rec);
    D_00220A4C = none;
    D_00220A50 = v;
    D_00220A58 = arg0;
    D_00220A54 = arg1;
    D_00220A60 = 0;
}
