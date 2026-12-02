/* Not matching yet: BYTES 30/252 (tools/try_func.py func_01EEFC44 --diff). Not part of the build. */
/* cflags: -Os -mno-split-addresses -fno-schedule-insns */
#include "common.h"

typedef struct Obj Obj;
typedef struct Vtbl Vtbl;

struct Vtbl {
    char _p0[0x3C];
    s32 (*f3C)(Obj *);
};

struct Obj {
    char _p0[0xA4];
    Obj *fA4;
    Obj *fA8;
    char _pAC[4];
    Vtbl *fB0;
    char _pB4[0x3A30 - 0xB4];
    s32 f3A30;
    char _p3A34[0x6358 - 0x3A34];
    char *f6358;
};

extern Obj *D_0016E430;
extern s32 D_0019C400[];
extern s32 D_0019C4F0[];

s32 func_0011AE00(char *, char *, s32);
s32 func_01EF3E04(void *);
void func_01F0C090(void *, s32);

s32 func_01EEFC44(void) {
    char *base;
    Obj *a0;
    Obj *v1;
    char **p;
    char **s0;
    char **s2;
    s32 i;
    s32 s1;

    a0 = D_0016E430->fA4;
    if (a0 != NULL) {
        v1 = D_0016E430->fA8;
        if (v1 != NULL) {
            if (v1->f3A30 != 0) {
                base = v1->f6358;
            } else {
                base = a0->f6358;
            }
            p = (char **)(base + 8);
            if (*p != NULL) {
                i = 0;
                s0 = p;
                s2 = s0;
                do {
                    s1 = func_01EF3E04(*s0);
                    s0++;
                    if (s1 == 0) {
                        func_01F0C090(D_0019C400, 0x71C);
                    }
                    if (func_0011AE00((char *)s1, (char *)D_0019C4F0, 9) == 0) {
                        return ((Obj *)*s2)->fB0->f3C((Obj *)*s2);
                    }
                    i++;
                    if (i >= 0x100) {
                        break;
                    }
                    s2++;
                } while (*s0 != NULL);
            }
        }
    }
    return 0;
}
