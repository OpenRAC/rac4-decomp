#include "common.h"

typedef struct Col {
    f32 x0;
    f32 x4;
    f32 x8;
    f32 xC;
    s32 x10;
    s32 x14;
} Col;

typedef struct Disp {
    s32 x0;
    s32 x4;
    s32 x8;
} Disp;

typedef struct Obj Obj;
typedef struct VT {
    u8 pad0[0x28];
    void (*f28)(Obj *, s32, Col *, s32);
} VT;
struct Obj {
    u8 pad0[8];
    VT *vt;
    u8 padC[0x40 - 0xC];
    void *list[(0x1E8 - 0x40) / 4];
    s32 count;
};

extern Disp D_001DFD70;
extern u8 D_00220B58;
extern u32 *D_00221F20;
extern u8 D_0020C470[];

extern s32 func_0050DEE0(Obj *, s32);
extern void func_004E88B8(s32, u64, s32);
extern void func_0044B7B8(s32);
extern void func_0044B7D0(void);
extern void func_00502E40(f32, f32, f32, f32);
extern void func_00502E68(void);
extern void func_0050D348(void *, Col *, s32, f32);

void func_0050DF08(Obj *o, s32 arg1, s32 arg2, f32 scale) {
    Col c;
    s32 i;
    s32 j;

    c.x0 = 0.0f;
    c.x4 = 0.0f;
    c.x8 = 1.0f;
    c.xC = 1.0f;
    c.x10 = 0;
    c.x14 = 0;
    o->vt->f28(o, arg1, &c, 1);
    if (func_0050DEE0(o, 2) != 0) {
        func_004E88B8(0x4E, (D_001DFD70.x8 >> 13) | 0x31000000, 0);
        func_004E88B8(0x4C, ((D_001DFD70.x4 >> 13) | 0x80000) | 0xFFFFFFFF00000000ULL, 0);
        if (D_00220B58 != 0) {
            D_00221F20[0] = 0x30000015;
            D_00221F20[1] = (u32)D_0020C470;
            D_00221F20[2] = 0;
            D_00221F20[3] = 0x50000015;
            D_00221F20 += 4;
        }
        func_004E88B8(0x47, 0x3000D, 0);
        func_0044B7B8(0xFFFFFF);
    }
    if (func_0050DEE0(o, 1) != 0) {
        func_00502E40(c.x0, c.x4, c.x8, c.xC);
        for (i = 0; i < o->count; i++) {
            func_0050D348(o->list[i], &c, arg2, scale);
        }
        func_00502E68();
    } else {
        for (j = 0; j < o->count; j++) {
            func_0050D348(o->list[j], &c, arg2, scale);
        }
    }
    if (func_0050DEE0(o, 2) != 0) {
        func_0050DEE0(o, 4);
        func_004E88B8(0x4C, (D_001DFD70.x4 >> 13) | 0x80000, 0);
        func_004E88B8(0x4E, ((D_001DFD70.x8 >> 13) | 0x31000000) | 0x100000000ULL, 0);
        func_004E88B8(0x47, 0x7000D, 0);
        func_0044B7B8(0xFFFFF0);
    }
    if (func_0050DEE0(o, 8) != 0) {
        func_004E88B8(0x47, 0x3000D, 0);
        func_0044B7D0();
    }
}
