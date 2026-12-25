#include "common.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x48];
    void (*x48)(VObj *, f32, f32);
    u8 pad4C[0x54 - 0x4C];
    void (*x54)(VObj *, s32);
    void (*x58)(VObj *, f32, f32, s32);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xB0];
    VObj *xB0[0x35];
} ObjHead;

typedef struct {
    u8 pad0[0xB0];
    VObj *xB0[0x2F];
    VObj *x16C;
    VObj *x170;
    u8 pad174[0x180 - 0x174];
    VObj *x180;
    u8 pad184[0x260 - 0x184];
    s32 x260;
    u8 x264;
    u8 x265;
    u8 x266;
    u8 x267;
    u8 x268;
    u8 pad269[0x26C - 0x269];
    s32 x26C;
    s32 x270;
    s16 x274;
    u8 pad276[0x358 - 0x276];
    s32 x358;
    u8 x35C;
} Obj;

typedef struct {
    f32 v[6];
} F6;

extern u8 D_00171DB8[];
extern F6 D_004BD760;
extern u8 D_004EBD30[];
extern u8 D_004EBF48[];
extern u8 D_004EC160[];
extern u8 D_004EC378[];
extern u8 D_004EC590[];
extern u8 D_004EC7A8[];

extern void func_L00_007697C0(s32 id);
extern void func_L00_0071F960(Obj *);
extern void func_L00_0071F9F8(Obj *, s32, u32);
extern void func_L00_00744270(void);
extern void func_L00_007442E8(u8 *, s32);
extern void func_L00_0071F230(Obj *);
extern void func_L00_007458E8(Obj *);

void func_L00_00745008(Obj *p) {
    F6 tbl;
    VObj **pp;
    s32 i;
    f32 f;

    if (p->x264) {
        func_L00_007697C0(10);
    }
    func_L00_0071F960(p);
    func_L00_0071F9F8(p, 0xA3, 0xFFFFFFFF);
    func_L00_00744270();
    if (p->x268) {
        p->x270 = 2;
        func_L00_007442E8(D_004EBD30, 2);
    } else {
        switch (D_00171DB8[0xBD]) {
        case 2:
            p->x270 = 3;
            func_L00_007442E8(D_004EC160, 3);
            break;
        case 3:
            p->x270 = 3;
            func_L00_007442E8(D_004EC378, 3);
            break;
        case 4:
            p->x270 = 3;
            func_L00_007442E8(D_004EC590, 3);
            break;
        case 5:
            p->x270 = 4;
            func_L00_007442E8(D_004EC7A8, 4);
            break;
        case 0:
        case 1:
        default:
            p->x270 = 4;
            func_L00_007442E8(D_004EBF48, 4);
            break;
        }
    }
    switch (D_00171DB8[0xBD]) {
    case 2:
        p->x180->x58->x48(p->x180, 0.9f, 0.9f);
        break;
    case 3:
        p->x180->x58->x48(p->x180, 0.9f, 0.9f);
        p->x16C->x58->x48(p->x16C, 0.9f, 0.9f);
        p->x170->x58->x48(p->x170, 0.85f, 0.85f);
        break;
    }
    func_L00_0071F230(p);
    tbl = D_004BD760;
    pp = ((ObjHead *)p)->xB0;
    for (i = 0; i < 0x35; i++) {
        if (i < 0x2F) {
            pp[i]->x58->x54(pp[i], 0);
            pp[i]->x58->x58(pp[i], 1.0f, 0.0f, 0);
        } else {
            f = tbl.v[i - 0x2F];
            pp[i]->x58->x54(pp[i], 0);
            pp[i]->x58->x58(pp[i], f, 0.0f, 1);
        }
    }
    p->x265 = 0;
    p->x267 = 0;
    p->x274 = 0;
    p->x358 = 0;
    {
        s32 one = 1;
        p->x26C = one;
        p->x266 = one;
    }
    func_L00_007458E8(p);
    p->x35C = 0;
    p->x260 = -1;
}
