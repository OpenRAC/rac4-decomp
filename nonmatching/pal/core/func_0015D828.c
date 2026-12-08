/* Not matched: PAL SCES_532.85.
 * Exact, but only with func_0015DD78 returning a value.
 * Retail tests the result of func_0015DD78, which src/core/0015DD78.c defines as void,
 * so it stays out of src/ until that definition returns s32.
 * Reproduce: python3 tools/check_func.py --version pal func_0015D828 nonmatching/pal/core/func_0015D828.c --diff
 */
#include "common.h"

typedef struct {
    u8 bytes[0x90];
} Block90;

typedef struct {
    s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24;
} Obj;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x1C - 0xC];
    s32 f1C;
    u8 pad20[0x149 - 0x20];
    u8 f149;
    u8 pad14A[0x251 - 0x14A];
    u8 f251;
    u8 pad252[0x265 - 0x252];
    u8 f265;
    u8 pad266[0x63C - 0x266];
    s16 f63C;
    u8 pad63E[0x644 - 0x63E];
    s32 f644[10];
    u8 pad66C[0x694 - 0x66C];
    s32 f694;
    u8 pad698[0x7F9 - 0x698];
    u8 f7F9[10];
    u8 f803[10][16];
    u8 f8A3[10];
    u8 pad8AD[0x8B0 - 0x8AD];
    s32 f8B0[10];
    u8 f8D8[0xC60];
    u8 pad1538[0x15F0 - 0x1538];
    Block90 f15F0;
    u8 f1680;
    u8 f1681;
} Profile;

extern Profile D_001721E0;
extern Block90 D_00172150;
extern Obj D_00212150;
extern s32 D_0021E12C;

extern s32 func_001629A8(void);
extern s32 func_0015DDA8(Obj *o);
extern s32 func_00161350(void);
extern s32 func_00161BA0(void);
extern void func_0011A518(void *, s32, s32);
extern s32 func_0015DBC8(void);
extern s32 func_0015DD78(void);
extern void func_0015C760(void);
extern void func_0015E718(void);
extern s32 func_01E9E580(s32 arg0);
extern void func_0015F3F0(void);

s32 func_0015D828(void) {
    s32 i;

    D_0021E12C = func_001629A8();
    func_0015DDA8(&D_00212150);
    if (func_00161350() != 0) {
        return 1;
    }
    func_00161BA0();
    D_001721E0.f4 = 1;
    D_001721E0.f8 = 0;
    D_001721E0.f1C = 0;
    D_001721E0.f63C = 0;
    D_001721E0.f251 = 0;
    D_001721E0.f15F0 = D_00172150;
    D_001721E0.f1680 = 0;
    D_001721E0.f1681 = 0;
    for (i = 0; i < 10; i++) {
        D_001721E0.f644[i] = -1;
        D_001721E0.f7F9[i] = 0;
        D_001721E0.f803[i][0] = 0;
        D_001721E0.f8A3[i] = 0xFF;
        D_001721E0.f8B0[i] = -1;
    }
    D_001721E0.f694 = 0;
    func_0011A518(D_001721E0.f8D8, 0, 0xC60);
    if (func_0015DBC8() != 0) {
        return 1;
    }
    D_001721E0.f0 = 4;
    if (func_0015DD78() != 0) {
        return 1;
    }
    func_0015C760();
    func_0015E718();
    func_01E9E580((s32)&D_001721E0.f149);
    D_001721E0.f265 = 0;
    D_001721E0.f0 = 5;
    func_0015F3F0();
    return 0;
}
