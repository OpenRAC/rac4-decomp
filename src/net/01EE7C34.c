/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_0011A8A0(const char *, const char *);
extern s32 func_01EE6B80();
extern s32 func_01EE7B78(void *arg0);
extern s32 func_01EE7FDC(u8 *arg0);
extern s32 func_01EE8010(u8 *arg0);
extern s32 func_01EE944C(u8 *arg0);
extern s32 func_01EE94F8(u8 *arg0);
extern void *func_01EE98D8(void *arg0, s32 arg1);
extern u8 *func_01EEE12C(void);
extern u8 *func_01EEE2DC(void);
extern u8 *func_01EEE33C(void);
extern char *func_01EEFC44();
extern void func_01EF081C();
extern s32 func_01EF094C();
extern s32 func_01EF09DC();
extern void func_01EF3D40(u8 *arg0);
extern char D_0019B470[];
extern char D_0019B680[];

/* Runs the per-slot callbacks of the object, then checks the current state and queues or finishes the pending work. */
s32 func_01EE7C34(u8 *arg0) {
    s32 ok;
    s32 i;
    u8 *o;
    u8 *s;
    char *q;

    ok = 1;
    if (func_01EE7B78(arg0) != 0) {
        i = 0;
        while (i < 0x100 && func_01EE98D8(arg0, i) != NULL && ok != 0) {
            o = func_01EE98D8(arg0, i);
            i++;
            func_01EF3D40(o);
            ok = (*(s32 (**)(u8 *, u8 *))(*(u8 **)(o + 0xB0) + 0xC))(o, arg0);
        }
        if (ok != 0) {
            if (*(s32 *)(arg0 + 0x3A2C) == 0) {
                o = func_01EEE2DC();
            } else {
                o = func_01EEE33C();
            }
            if ((*(s32 (**)(u8 *))(*(u8 **)(o + 0xD8) + 0x38))(o) != 0
                && *(s32 *)(func_01EEE12C() + 0x24) == 0
                && *(s32 *)(func_01EEE12C() + 0x28) == 0) {
                s = arg0 + 0x3AD8;
                i = func_01EF09DC(s);
                if (func_01EF094C(s) == 0 && *(s32 *)(arg0 + 0x3A2C) != 0) {
                    func_01EE94F8(arg0);
                    return 0;
                }
                q = func_01EEFC44(func_01EEE12C());
                if (q == NULL || func_0011A8A0(q, D_0019B680) != 0) {
                    if (func_01EE6B80(arg0, func_01EF09DC(s), 0, 0, 0, D_0019B470) == 0) {
                        func_01EF081C(s, i);
                    }
                }
            } else {
                if ((*(s32 (**)(u8 *))(*(u8 **)(o + 0xD8) + 0x3C))(o) != 0 || func_01EE944C(arg0) != 0) {
                    func_01EE6B80(arg0, func_01EF09DC(arg0 + 0x3AD8), 0, 0, 0, D_0019B470);
                }
            }
            func_01EE7FDC(arg0);
            func_01EE8010(arg0);
        }
    }
    return ok;
}
