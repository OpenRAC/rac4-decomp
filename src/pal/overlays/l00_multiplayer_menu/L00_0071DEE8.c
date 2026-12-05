#include "common.h"
#include "menu_network_session.h"

typedef struct Type1 {
    s8 f0[11];
} Type1;

typedef struct Type2 {
    s8 f0[0x101];
    Type1 f101;
    s8 pad10C[0xF6];
    u8 pad202[2];
    s32 f204;
} Type2;

typedef struct Type7 {
    s8 f0[16];
    s32 f10;
} Type7;

typedef struct Type3 {
    s32 f0;
    Type7 f4;
    u8 pad18[0x30];
    s32 f48;
} Type3;

typedef struct Type4 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Type4;

typedef struct Type5 {
    Type3 *f0;
    Type4 *f4;
    Type4 *f8;
    s32 fC;
    Type2 *f10;
    void *f14;
    const char *f18;
    void *f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} Type5;

typedef struct Type6 {
    Type2 f0;
    u8 pad208[8];
    Type5 f210;
    Type3 f240;
    u8 pad28C[4];
    Type4 f290;
    u8 pad2A4[0xC];
    Type4 f2B0;
    u8 pad2C4[0xC];
} Type6;

extern const Type1 D_L00_00220DF8;
extern s8 D_L00_00220DE8[];
extern char D_L00_004B9AC8[];
extern const Type7 D_L00_004B9AB0;
extern s32 D_0021DFF4__pal;
extern s32 D_0021DFF8__pal;
extern s32 D_0021DFFC__pal;
extern s32 D_0021E000__pal;
extern s32 D_0021E004__pal;
extern void func_01EEF7A0(void *);
extern s32 func_0011D920(s8 *, s8 *, ...);
extern void func_01EEF7E4(u8 *);
extern s32 func_00146D10(void);
extern u8 *func_01EEE654(Type5 *);

/* Initialize the network client and retain its handle for the menu. */
void func_L00_0071DEE8(void) {
    Type6 local;
    s32 value;
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;

    func_01EEF7A0(&local.f0);
    func_0011D920(local.f0.f0, D_L00_00220DE8);
    local.f0.f204 = 0;
    local.f0.f101 = D_L00_00220DF8;

    func_01EEF7E4((u8 *)&local.f210);
    local.f240.f0 = 1;
    local.f240.f4 = D_L00_004B9AB0;
    value = func_00146D10();

    local.f240.f48 = value;
    fC = D_0021DFF4__pal;
    f0 = D_0021DFF8__pal;
    f4 = D_0021DFFC__pal;
    f8 = D_0021E000__pal;
    f10 = D_0021E004__pal;
    local.f2B0.fC = fC;
    local.f2B0.f0 = f0;
    local.f2B0.f4 = f4;
    local.f2B0.f8 = f8;
    local.f2B0.f10 = f10;
    local.f290.fC = fC;
    local.f290.f0 = f0;
    local.f290.f4 = f4;
    local.f290.f8 = f8;
    local.f290.f10 = f10;
    local.f210.f0 = &local.f240;
    local.f210.f4 = &local.f290;
    local.f210.f8 = &local.f2B0;
    local.f210.fC = 3;
    local.f210.f18 = D_L00_004B9AC8;
    local.f210.f10 = &local.f0;
    local.f210.f14 = NULL;
    local.f210.f1C = NULL;
    D_0021DF68 = func_01EEE654(&local.f210);
}
