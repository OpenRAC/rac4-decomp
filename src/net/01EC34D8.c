/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad0[0x60];
    void (*shutdown)(s32);
} NetHooks_1EC34D8;

extern s32 D_00169540;
extern u32 D_00169544;
extern s32 D_00169548;
extern s32 D_0016954C;
extern s32 D_00169550;
extern s32 D_00169554;
extern NetHooks_1EC34D8 *D_001681A0;
extern u8 D_001B69C0[];

extern s32 func_01EC3460();
extern s32 func_01EC3498(void);
extern s32 func_01EA7408(void);
extern s32 func_01EA9D98(void *);
extern s32 func_01EA9DE0(void *);
extern void func_01EA8EC8(s32, s32);
extern void func_01EA74A0(void);
extern void func_01EA95C0(s32 *);
extern void func_01EC5070(u32, s32);

s32 func_01EC34D8(s32 arg0) {
    if (D_00169540 == 0) {
        s32 r = func_01EA7408();
        s32 r2;

        if (r != 0) {
            return r;
        }
        r2 = func_01EA9D98(D_001B69C0);
        if (r2 != 0) {
            return r2;
        }
        D_00169554 = 1;
        D_00169548 = 0;
        D_00169544 = 0;
        if (D_001681A0 != 0) {
            func_01EA8EC8(0, arg0);
        } else {
            func_01EA8EC8(0, 0);
        }
    }
    D_00169540++;
    return 0;
}

s32 func_01EC3580(void) {
    u32 i = 0;
    s32 r = func_01EC3460();
    s32 r2;

    if (r != 0) {
        return r;
    }
    if (D_00169540 == 1) {
        if (D_00169544 != 0) {
            do {
                func_01EC5070(i, 6);
                i++;
            } while (i < D_00169544);
        }
        func_01EA74A0();
        if (D_00169548 != 0) {
            func_01EA95C0(&D_00169548);
        }
        D_00169548 = 0;
        D_00169544 = 0;
        if (D_0016954C != 0) {
            func_01EA95C0(&D_0016954C);
            D_00169550 = 0;
        }
        if (D_001681A0 != 0) {
            D_001681A0->shutdown(0);
        }
    }
    D_00169540--;
    func_01EC3498();
    if (D_00169540 == 0) {
        D_00169554 = 0;
        r2 = func_01EA9DE0(D_001B69C0);
        if (r2 != 0) {
            return r2;
        }
    }
    return 0;
}
