/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 D_0019D988[];
extern char D_0019D938[];
extern s32 func_0011A8A0(const char *, const char *);
extern s32 func_01EE394C(s32 *arg0);
extern s32 func_01EE3A18(s32, void *);
extern void **func_01EFF990(void);
extern void func_01F0C090(char *arg0, s32 arg1);

void *func_01EFE388(s32 a0, s32 *a1, void **a2) {
    void **p;
    void *x;
    void *e;
    s32 i;
    s32 s;

    if (a1 == 0) {
        func_01F0C090(D_0019D938, 0xB0);
    }
    if (a2 == 0) {
        func_01F0C090(D_0019D938, 0xB1);
    }
    p = func_01EFF990();
    while (!(*(s32 (**)(void *, s32 *))((u8 *)*p + 0x18))(p, a1)) {
        a1 = (s32 *)func_01EE394C(a1);
        if (!a1) {
            func_01F0C090(D_0019D938, 0xBE);
        }
    }
    s = func_01EE3A18((s32)a1, D_0019D988);
    if (!s) {
        func_01F0C090(D_0019D938, 0xC4);
    }
    for (i = 0; i < 0x100; i++) {
        x = a2[i];
        if (x) {
            e = (void *)(*(s32 (**)(void *))(*(u8 **)((u8 *)x + 0xB0) + 0x3C))(x);
            if (!e) {
                func_01F0C090(D_0019D938, 0xCB);
            }
            if (!func_0011A8A0((const char *)e, (const char *)s)) {
                return a2[i];
            }
        }
    }
    return 0;
}
