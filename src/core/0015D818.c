#include "common.h"

typedef struct {
    u8 data[0x90];
} Struct90_15D818;

typedef struct {
    u8 f0;
    u8 pad1[0xF];
} Sub10_15D818;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x10];
    s32 f1C;
    u8 pad20[0x149 - 0x20];
    u8 f149;
    u8 pad14A[0x251 - 0x14A];
    u8 f251;
    u8 pad252[0x265 - 0x252];
    u8 f265;
    u8 pad266[0x63C - 0x266];
    s16 f63C;
    u8 pad63E[6];
    s32 f644[10];
    u8 pad66C[0x694 - 0x66C];
    s32 f694;
    u8 pad698[0x7F9 - 0x698];
    u8 f7F9[10];
    Sub10_15D818 f803[10];
    u8 f8A3[10];
    u8 pad8AD[3];
    s32 f8B0[10];
    u8 f8D8[0xC60];
    u8 pad1538[0x15F0 - 0x1538];
    Struct90_15D818 f15F0;
    u8 f1680;
    u8 f1681;
} Struct_00172160;

extern s32 D_0021E0A4;
extern u8 D_002120D0[];
extern Struct90_15D818 D_001720D0;
extern Struct_00172160 D_00172160;

s32 func_001629A0(void);
void func_0015DDA8(void *);
s32 func_00161350(void);
s32 func_00161BA0(void);
void *func_0011A518(void *, s32, s32);
s32 func_0015DBB8(void);
s32 func_0015DD78(void);
void func_0015C760(void);
void func_0015E718(void);
s32 func_01E9E580(void *);
void func_0015F3F0(void);

s32 func_0015D818(void) {
    s32 i;
    D_0021E0A4 = func_001629A0();
    func_0015DDA8(D_002120D0);
    if (func_00161350() != 0) {
        return 1;
    }
    func_00161BA0();
    D_00172160.f4 = 1;
    D_00172160.f8 = 0;
    D_00172160.f1C = 0;
    D_00172160.f63C = 0;
    D_00172160.f251 = 0;
    D_00172160.f15F0 = D_001720D0;
    D_00172160.f1680 = 0;
    D_00172160.f1681 = 0;
    for (i = 0; i < 10; i++) {
        D_00172160.f644[i] = -1;
        D_00172160.f7F9[i] = 0;
        D_00172160.f803[i].f0 = 0;
        D_00172160.f8A3[i] = 0xFF;
        D_00172160.f8B0[i] = -1;
    }
    D_00172160.f694 = 0;
    func_0011A518(D_00172160.f8D8, 0, 0xC60);
    if (func_0015DBB8() == 0) {
        D_00172160.f0 = 4;
        if (func_0015DD78() == 0) {
            func_0015C760();
            func_0015E718();
            func_01E9E580(&D_00172160.f149);
            D_00172160.f265 = 0;
            D_00172160.f0 = 5;
            func_0015F3F0();
            return 0;
        }
    }
    return 1;
}
