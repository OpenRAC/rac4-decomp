/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse */
#include "common.h"

extern s32 func_0011D5D8(const char *fmt,...);
extern void *func_01EE3570(s32 a, s32 pool);
extern void *func_01EE3600();
extern void func_01EE3770(void *a, s32 b, s32 c);
extern s32 func_01EE394C(s32 *arg0);
extern void *func_01EE3D48(s32);
extern char D_0019AD38[];
extern char D_0019AD40[];
extern char D_0019AD70[];
extern char D_0019ADA0[];
extern char D_0019ADD0[];
extern char D_0019AE00[];

/* Set up the object's list from the pair table in arg2; returns 2 while the debug log is armed. */
s32 func_01EE32FC(s32 *arg0, s32 arg1, s32 *arg2, u32 arg3) {
    s32 v;

    v = arg0[0];
    v = *(s32 *)v;
    if (v != 0) {
        func_0011D5D8(D_0019AD38);
        func_0011D5D8(D_0019AD40);
        func_0011D5D8(D_0019AD40);
        func_0011D5D8(D_0019AD70);
        func_0011D5D8(D_0019ADA0);
        func_0011D5D8(D_0019ADD0);
        func_0011D5D8(D_0019AE00);
        func_0011D5D8(D_0019AD40);
        func_0011D5D8(D_0019AD40);
        func_0011D5D8(D_0019AD38);
        return 2;
    }
    if (arg3 == 0 || arg3 == 2) {
        if (arg0[1] != 0) {
            arg1 = (s32)func_01EE3600(arg0[1]);
        } else {
            arg1 = (s32)func_01EE3570(arg1, (s32)func_01EE3D48(arg0[2]));
        }
        if (arg2 != NULL && arg2[0] != 0) {
            do {
                func_01EE3770((void *)arg1, arg2[0], arg2[1]);
                arg2 += 2;
            } while (arg2[0] != 0);
        }
        arg0[1] = arg1;
    }
    if (arg3 - 1 < 2) {
        arg1 = func_01EE394C((s32 *)arg0[1]);
        if (arg1 != 0) {
            arg0[1] = arg1;
        } else {
            *(s32 *)arg0[0] = arg0[1];
            arg0[1] = 0;
        }
    }
    return 0;
}
