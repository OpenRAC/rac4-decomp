#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} Pair;

typedef struct {
    u8 pad0[0x8];
    s32 x8;
    u8 padC[0x14 - 0xC];
    s32 x14;
    u8 pad18[0x20 - 0x18];
    s32 x20;
    s32 x24;
    s32 x28;
    s32 x2C;
    u8 pad30[0x3C - 0x30];
    s32 x3C;
    Pair x40[10];
    s32 x90;
    u8 pad94[0x198 - 0x94];
    s32 x198;
    u8 pad19C[0x1DC - 0x19C];
    u8 x1DC[0x84];
    u8 x260;
    u8 pad261[2];
    u8 x263;
} State172160;

typedef struct {
    u8 x0[0x140];
    u8 x140[0x24];
    s32 x164;
    s32 x168;
    s32 x16C;
    s32 x170;
    s32 x174;
    s32 x178;
    s32 x17C;
    s32 x180;
    s32 x184;
    s32 x188;
    s32 x18C;
    s32 x190;
    s32 x194;
} GameCfg;

typedef struct {
    u16 x0;
    u8 pad2[0x15 - 0x2];
    u8 x15[0x28 - 0x15];
    s32 x28;
    s32 x2C;
    s32 x30;
    s32 x34;
    u8 x38[0x40];
    u8 x78[0x40];
    s32 xB8;
    s32 xBC;
    s32 xC0;
    s32 xC4;
    s32 xC8;
    s32 xCC;
    s32 xD0;
    s32 xD4;
    s32 xD8;
    s32 xDC;
    s32 xE0;
    s32 xE4;
} CreateReq;

typedef struct {
    u8 x0;
    u8 pad1[7];
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
    u8 x1C;
    u8 pad1D[0x64 - 0x1D];
    void *x64;
} NetCtx;

extern s32 func_L00_0076FF18(u8 *);
extern void func_0015F3F0(void);
extern s32 func_L00_0070C410(s32);
extern s32 func_L00_0070C7F0(s32, void *);
extern void func_0011A518(void *, s32, s32);
extern s32 func_00146D10(void);
extern s32 func_0011AB04(void *);
extern void func_L00_005C1758(void *, void *, s32);
extern char *func_0011A9EC(void *, void *);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 func_01ED6B28(void *, void *, s32);
extern void func_L00_0076F200(void);
extern void func_0015A050(void);
extern s32 func_L00_00774650(void *, s32);
extern void func_00161148(s32);
extern s32 func_00161128(void);
extern s32 func_L00_0076EAE8(u8 *, s32, void *, s32, s32, s32, s32);
extern void func_0015B848(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0015B960(void);
extern s32 func_0015AA58(void);
extern void func_01E9E668(s32, s32 *);
extern s32 func_0015B970(s32);
extern void func_L00_0076F280(u8 *);
extern void func_00161A98(s32);
extern void func_00162760(s32);

extern NetCtx *D_002233A4;
extern s32 D_0021DBC0;
extern State172160 D_00172160;
extern u16 D_00221808[];
extern u8 *D_0021DFE8;

s32 func_L00_0076EDD8(u8 *arg0, GameCfg *arg1, s32 arg2, s32 arg3, s32 arg4) {
    CreateReq req;
    s32 sp120;
    s32 s5;
    NetCtx *s4;
    void *s2;
    s32 i;

    s5 = func_L00_0076FF18(arg0);
    if (s5 == 0) {
        return 0;
    }
    func_0015F3F0();
    arg0[3] = 0;
    arg0[0x11] = 0;
    s4 = D_002233A4;
    s2 = s4->x64;
    D_0021DBC0 = func_L00_0070C7F0(func_L00_0070C410(5), arg1);
    func_0011A518(&req, 0, sizeof(req));
    req.x28 = func_00146D10();
    req.x34 = arg1->x16C;
    req.xE0 = (D_00172160.x263 != 0) ? 4 : 0;
    func_L00_005C1758(req.x38, arg1->x0, func_0011AB04(arg1->x0));
    func_L00_005C1758(req.x78, arg1->x140, func_0011AB04(arg1->x140));
    req.xC0 = arg1->x178;
    req.xC4 = arg1->x17C;
    req.xC8 = arg1->x180;
    req.xCC = arg1->x184;
    req.xD0 = arg1->x188;
    req.xD4 = arg1->x18C;
    req.xD8 = arg1->x190;
    req.xDC = arg1->x194;
    req.x30 = arg1->x164;
    req.x2C = arg1->x168;
    req.xB8 = arg1->x170;
    req.xBC = arg1->x174;
    func_0011A9EC(req.x15, s2);
    req.x0 = D_00221808[0];
    arg0[1] = 1;
    s4->x0 = 1;
    s4->x8 = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    if (func_01ED6B28(&req, (void *)func_L00_0076F200, 0) != 0) {
        arg0[1] = 0;
        s4->x10 = 0x32;
        if (s4->x14 == 0) {
            s4->x14 = 0x32;
        }
        return 0;
    }
    while (arg0[1] != 0) {
        s4->x1C = 1;
        func_0015A050();
        s4->x1C = 0;
        if (func_L00_00774650(s4, 1) == 0) {
            s5 = 0;
            break;
        }
    }
    s4->x0 = 0;
    arg0[1] = 0;
    if (s4->x10 != 0) {
        s5 = 0;
    }
    s4->x10 = 0;
    if (s5 != 0) {
        func_00161148(1);
        s5 = func_L00_0076EAE8(arg0, func_00161128(), arg1->x140, arg2, req.xE0, 0, -1);
        if (s5 != 0) {
            func_0015B848(arg1,
                          arg1->x168, arg1->x164, arg1->x16C,
                          arg1->x170, arg1->x174, arg1->x178,
                          arg1->x17C, arg1->x180, arg1->x184,
                          arg1->x188, arg1->x18C, arg1->x190,
                          arg1->x194);
            func_0015B960();
            D_00172160.x20 = D_00172160.x14;
            D_00172160.x24 = arg1->x164;
            D_00172160.x2C = arg2;
            D_00172160.x198 = func_L00_0070C7F0(func_L00_0070C410(3), arg1);
            D_00172160.x3C = arg3;
            for (i = 0; i < arg3; i++) {
                D_00172160.x40[i].a = arg4;
                D_00172160.x40[i].b = (s32)func_0012FEB0(func_0012E370(), 0x24000) + 0x2710;
            }
            D_00172160.x90 = arg4;
            func_0011A9EC(D_00172160.x1DC, arg1->x140);
            if (D_0021DFE8 != NULL) {
                *(u16 *)(D_0021DFE8 + 0x1A4) = (u16)D_00172160.x198;
            }
            if (s5 != 0) {
                if (D_00172160.x260 != 0) {
                    if (func_0015AA58() != 0) {
                        s5 = 0;
                    }
                }
            }
            if (s5 != 0) {
                func_01E9E668(D_00172160.x8, &sp120);
                s5 = func_0015B970(sp120);
            }
        }
    }
    if (s5 == 0) {
        func_L00_0076F280(arg0);
    } else {
        func_00161A98(6);
        func_00162760(1);
    }
    return s5;
}
