#include "common.h"

typedef struct {
    s32 f0;
    u8 f4;
    s32 f8;
} Type1;

typedef struct {
    u8 f0;
    s32 f4;
    s32 f8;
    Type1 fC[10];
    Type1 *f84[10];
    Type1 *fAC[10];
} Type2;

extern Type2 D_002F3508;

void func_00499B20(s32 idx, s32 flag) {
    Type1 *e = &D_002F3508.fC[idx];
    Type1 *o;
    s32 i;
    s32 k;
    s32 j;

    if (e->f0 < 0) {
        e->f0 = idx;
        for (i = 0; i < D_002F3508.f4; i++) {
            o = D_002F3508.f84[i];
            if ((o->f4 && flag && (e->f8 > o->f8 || (e->f8 == o->f8 && e->f0 < o->f0)))
                || (!o->f4 && !flag && (e->f8 > o->f8 || (e->f8 == o->f8 && e->f0 < o->f0)))
                || (!o->f4 && flag)) {
                break;
            }
        }
        for (k = D_002F3508.f4; i < k; k--) {
            D_002F3508.f84[k] = D_002F3508.f84[k - 1];
        }
        D_002F3508.f84[i] = e;
        D_002F3508.f0 = 1;
        D_002F3508.f4++;
    }
    if (flag && !e->f4) {
        e->f4 = 1;
        D_002F3508.f8 = 0;
        for (j = 0; j < 10; j++) {
            o = &D_002F3508.fC[j];
            if (o->f0 >= 0 && o->f4) {
                D_002F3508.fAC[D_002F3508.f8++] = o;
            }
        }
        D_002F3508.f0 = 1;
    }
}
