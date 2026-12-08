/* cflags: @ee29 -O2 -G0 */
/* Not matched: PAL SCES_532.85.
 * Exact, but only with func_00142380 returning a value.
 * Retail keeps the result of func_00142380 (compared with -1), but src/core/00142380.c
 * defines it as void, so it stays out of src/ until that definition returns s32.
 * Reproduce: python3 tools/check_func.py --version pal func_001418E8 nonmatching/pal/core/func_001418E8.c --diff
 */
#include "common.h"

typedef struct {
    s32 f0;
    u8 pad4[0xA8 - 0x4];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
    u8 padC0[0xE8 - 0xC0];
    s32 fE8;
    u32 fEC;
    u8 padF0[0x184 - 0xF0];
    s32 f184;
    u8 pad188[0x834 - 0x188];
    s32 f834;
    u8 pad838[0x858 - 0x838];
    s32 f858;
    u8 pad85C[0x878 - 0x85C];
    s32 f878;
} X;
typedef struct {
    u8 pad0[0x40];
    X *f40;
} Obj;

extern char D_00195590[];
extern char D_001955D0[];
extern char D_00195610[];
extern void func_00146690(void *s, char *fmt, int x);
extern void func_001294F0(char *fmt, ...);
extern s32 func_00141148(X *p);
extern s32 func_00142F80(u8 *arg0);
extern s32 func_00142380(Obj *p, s32 b, s32 c);

/* Runs func_00141148 on o->f40 and dispatches each result until done; -1 on error, 1 when finished. */
s32 func_001418E8(Obj *o)
{
    X *x = o->f40;
    s32 r = 1;
    s32 res = 0;

    x->f0 = 0;
    if (x->fEC & 0x3F) {
        func_00146690(x, D_00195590, x->fEC);
        return -1;
    }
    if (x->f878 != 0) {
        func_001294F0(D_001955D0);
        return -1;
    }
    x->f834 = 0;
    do {
        if (res != -1) {
            do {
                r = func_00141148(x);
                if (r < 0) {
                    return -1;
                }
                if (r == 0) {
                    break;
                }
                if (x->f184 == x->fE8) {
                    break;
                }
            } while (x->f858 != 0);
        }
        switch (r) {
        case 0:
            break;
        case 1:
            func_00142F80((u8 *)o);
            x->f0 = 1;
            break;
        case 2:
            x->fBC = 0;
            x->fB8 = 0;
            x->fB4 = 0;
            res = func_00142380(o, 0, x->fA8);
            x->fB4++;
            break;
        case 3:
            res = func_00142380(o, x->fB8, x->fAC);
            x->fB8++;
            break;
        case 4:
            res = func_00142380(o, x->fBC, x->fB0);
            x->fBC++;
            break;
        }
        if (x->f878 != 0) {
            func_001294F0(D_00195610);
            return -1;
        }
        if (x->f834 != 0) {
            return 1;
        }
    } while (x->f0 == 0);
    return 1;
}
