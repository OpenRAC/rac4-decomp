/* Not matching yet: BYTES 277/412 (tools/try_func.py func_01EFEBA8 --diff). Not part of the build. */
/* cflags: -G0 -fno-strength-reduce */
#include "common.h"

typedef struct {
    char _p0[0x3C];
    char *(*f3C)(void *);
} Vtbl;

typedef struct {
    char _p0[0xB0];
    Vtbl *fB0;
    s32 fB4;
} Type1;

extern s32 func_0011A8A0(const char *, const char *);
extern char *func_0011A9EC(char *, char *);
extern void func_01F0C090(char *, s32);
extern char D_0019D9E8[];
extern char D_0019DA58[];

void func_01EFEBA8(char *arg0, Type1 *arg1) {
    char *name;
    char *s0;
    s32 *slot;
    s32 s4;
    s32 s5;
    s32 s6;
    s32 s7;
    s32 j;

    if (arg1 == NULL) {
        func_01F0C090(D_0019D9E8, 0xC7);
    }
    name = arg1->fB0->f3C(arg1);
    if (name == NULL) {
        func_01F0C090(D_0019D9E8, 0xCA);
    }
    s6 = 0;
    s7 = 0x460;
    s5 = 0;
    s0 = arg0 + 0x3E4;
    s4 = 0;
    do {
        if (func_0011A8A0(name, s0) == 0) {
            j = 0;
            do {
                slot = (s32 *)((char *)arg0 + 4 + (s5 + j) * 4 + 0x2E0);
                j += 1;
                if (*slot == 0) {
                    *slot = (s32)arg1;
                    *(s32 *)((char *)arg0 + 4 + s7) += 1;
                    return;
                }
            } while (j < 0x40);
            func_01F0C090(D_0019D9E8, 0xDE);
            s6 += 1;
            goto next;
        }
        s6 += 1;
        if (func_0011A8A0(s0, D_0019DA58) == 0) {
            func_0011A9EC(s0, name);
            *(s32 *)((char *)arg0 + 4 + s4 + 0x2E0) = (s32)arg1;
            *(s32 *)((char *)arg0 + 4 + s4 + 0x460) += 1;
            arg1->fB4 += 1;
            return;
        }
    next:
        s7 += 0x184;
        s5 += 0x61;
        s0 += 0x184;
        s4 += 0x184;
    } while (s6 < 0x40);
    func_01F0C090(D_0019D9E8, 0xEE);
}
