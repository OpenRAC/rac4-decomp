#include "common.h"

typedef struct {
    s32 f0;
    u8 f4;
    s32 f8;
    s32 fC;
    u8 f10;
    u8 pad11[0xF];
    s32 f20;
    s32 f24;
    s32 f28;
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0xF];
    char f1B[0x185];
} Type2;

extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern s32 func_L00_00709AC8(void *);
extern void func_L00_0070D1F0(void);

extern char D_00220B30[];
extern Type1 D_003B1738[];
extern s32 D_003F41E8[];
s32 D_00220B0C = 0;
s32 D_00220B04[1] = {4};

static __inline__ void reset_slot(Type1 *p) {
    p->f0 = -1;
    p->f4 = 0;
    p->f8 = 0;
    p->fC = -1;
    p->f10 = 0;
    p->f20 = 0;
    p->f24 = -1;
    p->f28 = D_00220B04[0];
}

// Submits a message for the matching entry and clears its state.
s32 func_L00_0070E398(s32 arg0) {
    Type2 rec;
    s32 i;
    s32 result = 0;
    s32 none;

    for (i = 0; i < 5; i++) {
        if (arg0 == D_003B1738[i].f0) {
            break;
        }
    }
    none = -1;
    i = i == 5 ? none : i;
    if (i != none) {
        rec.f0 = D_003F41E8[0];
        rec.f4 = 1;
        rec.f8 = arg0;
        func_0011D920(rec.f1B, D_00220B30, D_00220B0C);
        result = func_L00_00709AC8(&rec);

        reset_slot(&D_003B1738[i]);
        func_L00_0070D1F0();
    }
    return result;
}
