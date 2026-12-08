/* SIZE ours 480 / disc 500: struct copy and setup-loop code generation differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_0015D818 nonmatching/core/func_0015D818.c --diff
 */
#include "common.h"

extern u8 D_00172160[];
extern u8 D_001720D0[];
extern u8 D_002120D0[];
extern s32 D_0021E0A4;
extern s32 func_001629A0(void);
extern void func_0015DDA8(void *);
extern s32 func_00161350(void);
extern void func_00161BA0(void);
extern void *func_0011A518(void *, s32, u32);
extern s32 func_0015DBB8(void);
extern s32 func_0015DD78(void);
extern void func_0015C760(void);
extern void func_0015E718(void);
extern void func_01E9E580(void *);
extern void func_0015F3F0(void);

s32 func_0015D818(void) {
    u8 *state = D_00172160;
    s32 i;

    D_0021E0A4 = func_001629A0();
    func_0015DDA8(D_002120D0);
    if (func_00161350() != 0) {
        return 1;
    }
    func_00161BA0();
    *(s32 *)(state + 4) = 1;
    *(s32 *)(state + 8) = 0;
    *(s32 *)(state + 0x1C) = 0;
    *(u16 *)(state + 0x63C) = 0;
    state[0x251] = 0;
    __builtin_memcpy(state + 0x15F0, D_001720D0, 0x90);
    state[0x1680] = 0;
    state[0x1681] = 0;
    for (i = 0; i < 10; i++) {
        ((s32 *)(state + 0x644))[i] = -1;
        state[0x7F9 + i] = 0;
        state[0x803 + i * 0x10] = 0;
        state[0x8A3 + i] = 0xFF;
        ((s32 *)(state + 0x8B0))[i] = -1;
    }
    *(s32 *)(state + 0x694) = 0;
    func_0011A518(state + 0x8D8, 0, 0xC60);
    if (func_0015DBB8() != 0) {
        return 1;
    }
    *(s32 *)state = 4;
    if (func_0015DD78() != 0) {
        return 1;
    }
    func_0015C760();
    func_0015E718();
    func_01E9E580(state + 0x149);
    state[0x265] = 0;
    *(s32 *)state = 5;
    func_0015F3F0();
    return 0;
}
