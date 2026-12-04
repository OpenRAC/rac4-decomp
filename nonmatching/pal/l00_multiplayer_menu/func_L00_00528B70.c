/* cflags: @ee29 -O2 -G0 */
/* PAL draft. BYTES 14/416. The container and selected-slot pointers are assigned to $s4 and $s5 in the reverse order.
 * Compare from the PAL working checkout with tools/check_func.py --version pal.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00528B70
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00528B70.c --diff. */
#include "common.h"

typedef struct Type2 {
    void *f0;
    void *f4;
} Type2;

typedef struct Type1 {
    char _p0[0x4];
    Type2 *f4;
    s32 f8;
    char _pC[0x40 - 0xC];
    Type2 f40[8];
} Type1;

typedef struct Type3 {
    s32 f0;
    s32 f4;
    char f8[4];
    s32 fC;
} Type3;

extern char D_L00_004AE7E0[];

s32 func_L00_00527A98(void *, Type3 *);
void func_L00_004F89C8(s32, s32, s32, const char *, s32);
void *func_L00_004F80E0(void *);
void func_L00_005082C8(void *, Type3 *);
void func_L00_0051A3C8(void);
s32 func_L00_00526EF0(s32);
s32 func_L00_004F86D8(void *, Type3 *);
void func_L00_004F7EA0(void *);
void func_L00_004F8720(void *);
s32 func_L00_004FAFF0(void *, s32, s32, void *, s32);

s32 func_L00_00528B70(Type1 *arg0, Type3 *arg1) {
    s32 i;
    s32 ok = 0;

    i = func_L00_00527A98(NULL, arg1);
    if (i < 0) {
        func_L00_004F89C8(0x14, 0xC2, 0xF7, 0, 0);
        return 0;
    }
    if (arg0->f40[i].f0 != 0) {
        func_L00_005082C8(func_L00_004F80E0(arg0->f40[i].f0), arg1);
        func_L00_0051A3C8();
        if (arg1->f0 != 6 || !(func_L00_00526EF0(arg1->fC) & 1)) {
            if (func_L00_004F86D8(arg0->f40[i].f0, arg1) == 0) {
                if (i == 3 || i == 4) {
                    i = (i == 3) ? 4 : 3;
                    if (arg0->f40[i].f0 != 0) {
                        ok = func_L00_004F86D8(arg0->f40[i].f0, arg1) == 0;
                    }
                } else {
                    ok = 1;
                }
            }
        }
    }
    if (ok) {
        func_L00_004F7EA0(arg0->f40[i].f0);
        arg0->f40[i].f0 = 0;
        return 0;
    }
    if (arg0->f40[i].f4 != 0) {
        func_L00_004F8720(arg0->f40[i].f4);
    }
    func_L00_004FAFF0(arg1->f8, 1, 0xA, D_L00_004AE7E0, 0x11A);
    arg0->f40[i].f4 = arg1;
    arg0->f8 = 0;
    arg0->f4 = &arg0->f40[i];
    return 1;
}
