#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1C[0x48];
    s32 f64;
    s32 f68;
    s32 f6C;
    u8 pad70[4];
} Player004C1640; /* 0x74 */

typedef struct {
    u8 pad0[0x26E4];
    void* f26E4;
} State004C1640;

typedef struct {
    u8 pad0[0x2318];
    s32 f2318;
    u8 pad231C[0xBE4];
    void** f2F00;
} Obj004C1640;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Slot004C1640; /* 0xC */

typedef struct {
    s32 f0;
    s32 f4;
} Pair004C1640;

extern Player004C1640 D_0030B7F8[];
extern void* D_00221880;
extern void* D_00221888;
extern u8 D_001CDAB8[];
extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
extern Obj004C1640* D_0021EDB8;
extern Obj004C1640* D_003367B8[10];
extern s32* D_0021DDA4;
extern Slot004C1640 D_003D2180[10];
extern Pair004C1640 D_003D2298[10];
extern Pair004C1640 D_003D22E0[8];
extern s32 D_003D2320[8];

u8 D_0021F978 = 1;
f32 D_0021F97C = 0;
f32 D_0021F980 = 0;
f32 D_0021F984 = 0;
f32 D_0021F988 = 0;
f32 D_0021F98C = 0;
f32 D_0021F990 = 0;

s32 func_00505B20(void);
State004C1640* func_00510BE8(s32);
void func_004C4828(void);
void* func_004A1A60(void*, s32);
void func_005054F8(void*, s32);
s32 func_00499CA0(void*, s32);
s32 func_00506120(void*, s32);
void func_00504F68(void*, s32);
s32 func_004978C0(s32);
s32 func_00548DA0(void*, s32);
s32 func_00498120(s32);
void func_00505118(void*, f32*, f32*, s32*, s32*);
void func_00504238(void*, f32, f32);
void* func_00548D28(s32, s32);
s32 func_0054A7E0(void*, s32);
s32 func_004989F0(s32);
void func_00505328(void*, s32);
void func_004C2610(void);
s32 func_00549B38(void*, s32);
void* func_00549B00(s32);
void func_00504648(void*, f32*, f32*);
s32 func_00549CA0(void*, s32);
void* func_00549AE8(s32);
void func_004C3140(void);
void func_0049D170(s32, s32, void*);
void func_0049D280(s32, s32);
void func_0049C400();
void func_004C2FF8(void);
void func_004C31A8(void);
void func_0049C290(s32, s32);
void func_005058E0(void *, f32, f32);

void func_004C1640(void) {
    f32 sp0;
    f32 sp4;
    s32 sp8;
    s32 spC;
    s32 sp10;
    Player004C1640* s6;
    State004C1640* fp;
    s32 i;
    s32 m;
    s32 a;
    s32 j;
    s32 k;
    void *w;
    s32 s3;
    s32 s4;
    s32 s1;

    spC = func_00505B20();
    sp10 = -1;
    s6 = &D_0030B7F8[spC];
    fp = func_00510BE8(spC);

    s6->f0 = 0;
    s6->f10 = 0;
    s6->f14 = 0;
    s6->f18 = 0;
    s6->fC = 0;
    s6->f64 = 0;
    func_004C4828();
    func_005054F8(func_004A1A60(&D_00221880, 0x1D), 1);

    s6->f68 = func_00499CA0(D_001CDAB8 + 8, -1);
    func_005054F8(func_004A1A60(&D_00221880, 0x22), 1);
    func_00506120(func_004A1A60(&D_00221880, 0x22), s6->f68);

    s6->f6C = func_00499CA0(D_001CDAB8, -1);
    func_005054F8(func_004A1A60(&D_00221880, 0x21), 1);
    func_00506120(func_004A1A60(&D_00221880, 0x21), s6->f6C);

    if (D_0021EDD4 == 0) {
        if (D_0021EDD8 == 0) {
            sp10 = D_0021EDB8->f2318;
        } else if (D_0021EDD8 == 1) {
            {
                Obj004C1640** p = D_003367B8;
                Obj004C1640* obj = *p;
                for (j = 0; j < 10; j++) {
                    if (obj != NULL && ((s32)obj->f2F00[0x1A0 / 4] & 0x40)) {
                        sp10 = obj->f2318;
                    }
                    obj = *++p;
                }
            }
        }
    }

    for (a = 0; a < *D_0021DDA4; a++) {
        func_00504F68(func_004A1A60(&D_00221880, a + 0xDC), 0);
    }

    s6->fC = -1;
    for (s3 = 0; s3 < 10; s3++) {
        s4 = func_004978C0(s3);
        func_00504F68(func_004A1A60(&D_00221880, D_003D2180[s3].f8), 0);
        if (func_00548DA0(fp->f26E4, s4) != 0) {
            if (s6->fC < 0) {
                s6->fC = s3;
            }
            if (s4 == sp10 && s4 >= 0) {
                s6->fC = s3;
            }
            for (s1 = 0; s1 < *D_0021DDA4; s1++) {
                if (s4 == func_00498120(s1)) {
                    func_00505118(func_004A1A60(&D_00221880, D_003D2180[s3].f0), &sp0, &sp4, &sp8, &sp8);
                    func_00504238(func_004A1A60(&D_00221880, s1 + 0xDC), sp0, sp4);
                    func_00504F68(func_004A1A60(&D_00221880, s1 + 0xDC), 1);
                }
            }
            func_00504F68(func_004A1A60(&D_00221880, D_003D2180[s3].f0), 1);
            func_005054F8(func_004A1A60(&D_00221880, D_003D2180[s3].f0), *(u16*)((u8*)func_00548D28(s4, 0) + 0x36));
            func_005054F8(func_004A1A60(&D_00221880, D_003D2180[s3].f8), 0x7581);
            {
                s32 ret = func_0054A7E0(fp->f26E4, s4);
                if (ret != 0) {
                    func_00504F68(func_004A1A60(&D_00221880, D_003D2180[s3].f8), 1);
                    func_00505328(func_004A1A60(&D_00221880, D_003D2180[s3].f8), func_004989F0(ret));
                }
            }
        } else {
            func_00504F68(func_004A1A60(&D_00221880, D_003D2180[s3].f0), 0);
        }
    }

    func_004C2610();
    for (i = 1; i < 9; i++) {
        if (func_00549B38(fp->f26E4, i) != 0) {
            func_005054F8(func_004A1A60(&D_00221888, D_003D2298[i].f0), *(u16*)((u8*)func_00549B00(i) + 0x14));
        } else {
            func_005054F8(func_004A1A60(&D_00221888, D_003D2298[i].f0), 0x754B);
            func_00505328(func_004A1A60(&D_00221888, D_003D2298[i].f0), 0x80404040);
        }
    }

    if (D_0021F978 != 0) {
        D_0021F978 = 0;
        func_00504648(func_004A1A60(&D_00221888, D_003D22E0[0].f0), &D_0021F97C, &D_0021F980);
        func_00504648(func_004A1A60(&D_00221888, D_003D2320[0]), &D_0021F98C, &D_0021F990);
        D_0021F98C *= 0.75f;
        D_0021F990 *= 0.75f;
        D_0021F984 = D_0021F97C * 0.75f;
        D_0021F988 = D_0021F980 * 0.75f;
    }

    for (m = 0; m < 8; m++) {
        func_005058E0(func_004A1A60(&D_00221888, D_003D2320[m]), D_0021F98C, D_0021F990);
        if (func_00549CA0(fp->f26E4, m + 1) != 0) {
            func_005058E0(func_004A1A60(&D_00221888, D_003D22E0[m].f0), D_0021F984, D_0021F988);
            func_00504F68(func_004A1A60(&D_00221888, D_003D2320[m]), 1);
            func_005054F8(func_004A1A60(&D_00221888, D_003D22E0[m].f0), *(u16*)((u8*)func_00549AE8(m + 1) + 0x1C));
        } else {
            func_005058E0(func_004A1A60(&D_00221888, D_003D22E0[m].f0), D_0021F97C, D_0021F980);
            func_00504F68(func_004A1A60(&D_00221888, D_003D2320[m]), 0);
            func_00505328(func_004A1A60(&D_00221888, D_003D22E0[m].f0), 0x80404040);
            func_005054F8(func_004A1A60(&D_00221888, D_003D22E0[m].f0), 0x754B);
        }
    }

    for (a = 0; a < 3; a++) {
        s6->f10 = a;
        func_004C3140();
    }
    s6->f10 = 0;

    func_0049D170(spC, 0, func_004A1A60(&D_00221880, 0x23));
    func_0049D280(spC, 1);
    w = D_00221880;
    func_0049C400(spC, 0, w, func_004A1A60(&D_00221880, 0x23), 0);
    w = D_00221880;
    func_0049C400(spC, 1, w, func_004A1A60(&D_00221880, 0x23), 0);
    func_0049C400(spC, 2, func_004A1A60(&D_00221888, 0x29), func_004A1A60(&D_00221888, 0x2B), 0);
    func_0049C400(spC, 3, func_004A1A60(&D_00221888, 0x29), func_004A1A60(&D_00221888, 0x2B), 0);
    func_004C2FF8();
    func_004C31A8();
    func_0049C290(spC, 2);
    s6->f8 = 0xFF;
}
