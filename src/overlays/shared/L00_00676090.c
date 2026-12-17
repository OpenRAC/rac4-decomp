#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x250 - 0x14];
    u8 f250;
    u8 pad251[3];
    s32 f254;
    s32 f258;
    u8 pad25C[0x2C4 - 0x25C];
    s32 f2C4;
    u8 pad2C8[0x2D0 - 0x2C8];
    s32 f2D0;
    u8 pad2D4[0x1681 - 0x2D4];
    u8 f1681;
} Unk172160;

typedef struct {
    u8 pad0[0x11];
    u8 f11;
    u8 pad12[3];
    u8 f15;
} Unk1711A8;

typedef struct {
    u8 pad0[0x4];
    void* f4;
} Sub2F28;

typedef struct {
    u8 pad0[0x2EDC];
    u8 f2EDC;
    u8 f2EDD;
    u8 pad2EDE[0x2F00 - 0x2EDE];
    u8* f2F00;
    u8 pad2F04[0x2F28 - 0x2F04];
    Sub2F28* f2F28;
} Obj6A9160;

typedef struct {
    u8 f0[0xC0];
} StructC0;

extern s32 D_0021E6B4;
extern s32 D_0021E6B8;
extern s32* D_0021DDA4;
extern s32 D_0021DDB4;
extern s32 D_002222C4;
extern s32 D_0022232C;
extern s32 D_0021DE10;
extern Unk172160 D_00172160;
extern s32 D_00171B40[4];
extern s32 D_0021E734;
extern u8 D_00171D3D[16];
extern StructC0 D_002121A0[];
extern u8 D_002124F0[];
extern void* D_0021DFE8;
extern Unk1711A8 D_001711A8;
extern u128* D_0021EC80;
extern s32 D_0021E6A8;
extern s32 D_0021E730;
extern s32 D_0021E78C;

extern s32 func_L00_00676088(void);
extern Obj6A9160* func_L00_006A9160(s32);
extern void func_L00_006A9550(s32, s32);
extern void func_L00_005BCA18(u8*);
extern void func_L00_005F0F58(void);
extern s32 func_L00_005F5068(s32, s32, s32, s32, s32);
extern s32 func_L00_00593EC0(void);
extern void func_L00_005F5048(s32);
extern void func_L00_00675FB8(void);
extern void func_00161CF0(void);
extern s32 func_0015ADA8(void);
extern void func_L00_005BCBF0(void*, void*, s32);
extern void func_0015C750(s32);
extern void func_0015B370(void);
extern void func_01E9E798(void);
extern void func_0015C760(void);
extern void func_L00_00696160(void);
extern void func_L00_0067C7B8(void);
extern void func_L00_00603418(void);
extern void func_L00_005DCF70(void);
extern void func_L00_005FEA98(void);
extern void func_L00_0066D760(void);
extern void func_L00_005CB508(void);
extern void func_L00_006A9EF0(void);
extern void func_L00_006EAB20(void);
extern void func_L00_00607B68(void);
extern void func_L00_0059E6D8(void);
extern void func_L00_0066C2C8(void);
extern void func_L00_0066B1A8(void);
extern void func_L00_005CBF88(void);
extern void func_L00_005DE380(void);
extern s32 func_L00_005A00F8(s32);
extern s32 func_L00_0061F220(s32);
extern s32 func_L00_0061F240(s32);
extern void func_L00_0061E178(void);
extern void func_L00_0061E1C0(s32);
extern void func_L00_005C8F90(void);
extern void func_L00_00675FE0(void);

static __inline__ s64 check_21DE10(void) {
    s32 r = 0;
    if (D_0021DE10 == 0 || D_0021DE10 >= 0x28) {
        r = 1;
    }
    return r;
}

static __inline__ s32 min_s32(s32 a, s32 b) {
    return (a < b) ? a : b;
}

void func_L00_00676090(void) {
    s32 s0;
    s32 s1;
    s32 s2;

    if (func_L00_00676088() != 0) {
        return;
    }
    if (D_0021E6B4 != 0 || D_0021E6B8 != 0) {
        for (s1 = 0; s1 < *D_0021DDA4; s1++) {
            Obj6A9160* obj = func_L00_006A9160(s1);
            if (D_002222C4 >= 8 && (*(u32*)(obj->f2F00 + 0x1A4) & 0x800) && D_0021DDB4 == 0) {
                func_L00_006A9550(s1, 1);
                obj->f2EDD = 0xF;
            }
            if (obj->f2EDC != 0) {
                func_L00_005BCA18(&obj->f2EDD);
            }
        }
    }
    func_L00_005F0F58();
    if (D_0022232C != 0 && func_L00_005F5068(6, 1, 0, 0, 0) == 0) {
        func_L00_005F5048(func_L00_00593EC0() != 0);
        D_0022232C = 0;
        return;
    }
    func_L00_00675FB8();
    if (check_21DE10()) {
        func_00161CF0();
        func_0015ADA8();
        if (((f32)D_00172160.f2D0 > 1500.0f || D_00172160.f1681 != 0) && D_00172160.f258 == 0) {
            if (D_00172160.f1681 != 0) {
                D_00172160.f2C4 = 2;
            }
            if (D_00172160.f2C4 == 2) {
                goto do_mig;
            }
            if (D_00172160.f2C4 >= 3) {
                goto do_mig;
            }
            if (D_00172160.f2C4 != 0) {
            do_mig:
                D_0021E734 = 1;
                D_00171D3D[0] = 0;
                for (s0 = 0; s0 < *D_0021DDA4; s0++) {
                    Obj6A9160* obj = func_L00_006A9160(s0);
                    if (obj != NULL && obj->f2F28 != NULL && obj->f2F28->f4 != NULL) {
                        func_L00_005BCBF0(&D_002121A0[s0], obj->f2F28->f4, 0xC0);
                    }
                }
                func_L00_005BCBF0(D_002124F0, D_0021DFE8, 0x1C4);
                D_0021DFE8 = D_002124F0;
                func_0015C750(D_00172160.f10);
                func_0015B370();
                func_01E9E798();
                func_0015C760();
                {
                    u8* p = (u8*)&D_00172160;
                    *(s32*)(p + 0x258) = 1;
                    *(u8*)(p + 0x250) = 1;
                    *(s32*)(p + 0x254) = *(s32*)(p + 0x10);
                }
                for (s2 = 0; s2 < *D_0021DDA4; s2++) {
                    Obj6A9160* obj = func_L00_006A9160(s2);
                    if (obj != NULL && obj->f2F28 != NULL) {
                        obj->f2F28->f4 = &D_002121A0[s2];
                    }
                }
            }
        }
    } else {
        func_0015ADA8();
        func_L00_00696160();
    }
    func_L00_0067C7B8();
    func_L00_00603418();
    func_L00_005DCF70();
    func_L00_005FEA98();
    func_L00_0066D760();
    func_L00_005CB508();
    func_L00_006A9EF0();
    if (D_0021E6B4 == 0 && D_0021DDB4 != 0xB && (D_001711A8.f11 == 0 || D_001711A8.f15 != 0)) {
        func_L00_006EAB20();
    }
    func_L00_00607B68();
    *D_0021EC80 = 0;
    if (D_0021E6A8 == 0) {
        func_L00_0059E6D8();
    }
    if (D_0021E6A8 != 0) {
        if (D_0021E6B4 == 0 || D_0021E730 != 0) {
            func_L00_0066C2C8();
        }
    } else {
        func_L00_0066B1A8();
    }
    func_L00_005CBF88();
    func_L00_005DE380();
    s0 = 1;
    D_00171B40[0] = min_s32(0x05F5E0FF, D_00171B40[0]);
    if (func_L00_005A00F8(D_00171B40[0]) != 0 && func_L00_0061F220(0) != 3 && func_L00_0061F240(0) != 3) {
        s0 = 0;
    }
    if (s0 != 0) {
        func_L00_0061E178();
        for (s0 = 0; s0 < *D_0021DDA4; s0++) {
            func_L00_0061E1C0(s0);
        }
        func_L00_0061E1C0(4);
    }
    func_L00_005C8F90();
    func_L00_00675FE0();
    D_0021E78C = (D_0021E78C - 1 >= 0) ? (D_0021E78C - 1) : 0;
}
