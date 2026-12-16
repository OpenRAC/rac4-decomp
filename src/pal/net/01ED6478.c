/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct __attribute__((packed)) Type1 {
    s8 f0[0x66];
} Type1;

typedef struct Msg {
    s32 f0;
    s32 f4;
    s8 f8[0x100];
    s8 f108[0x40];
    s8 f148[0x68];
} Msg;

extern s32 func_0011D5D8(const char *fmt, ...);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern char *func_0011AFC8(char *, char *, s32);
extern s32 func_01ED4460(void);
extern s32 func_01ED4498(s8 *arg0, s32 arg1, s32 arg2);
extern s32 func_01ED5DD0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 func_01ED5860();
extern s32 D_00169CD0;
extern s32 D_00169CD4;
extern s32 D_00169D50;
extern s32 D_00169D54;
extern s8 D_001983F0[];
extern s8 D_00198428[];
extern s8 D_00198430[];
extern s8 D_00198450[];
extern Type1 D_001B7878;
extern s32 D_1BC84C;
extern s32 D_1BCA44;

/* Clears four terminator bytes, then sends the 0x66-byte block either through the queued request path
   (copying it to D_001B7878 first) or directly with func_01ED5DD0. */
s32 func_01ED6478__pal(Type1 *arg0, s32 arg1, s32 arg2) {
    Msg msg;

    arg0->f0[0x14] = 0;
    arg0->f0[0x25] = 0;
    arg0->f0[0x45] = 0;
    arg0->f0[0x65] = 0;
    if (D_00169CD0 != 1) {
        return -0xF;
    }
    if (D_00169D50 == 1 && func_01ED4460() != 0) {
        func_0011D5D8(D_001983F0);
        return -0xF;
    }
    if (D_00169CD4 == 0) {
        return -0x10;
    }
    D_1BCA44 = arg1;
    D_1BC84C = arg2;
    if (D_00169D50 == 1) {
        msg.f0 = D_00169D54;
        func_0011D920(msg.f148, D_00198428, 0);
        func_0011AFC8(msg.f8, &arg0->f0[0x26], 0x100);
        func_0011AFC8(msg.f108, &arg0->f0[0x46], 0x40);
        func_0011D5D8(D_00198430);
        func_0011D5D8(D_00198450, msg.f8);
        D_001B7878 = *arg0;
        return func_01ED4498((s8 *)&msg, (s32)func_01ED5860, 0) == 0 ? 0 : -5;
    }
    if (func_01ED5DD0(1, 7, 0x66, (s32)arg0) != 0) {
        return -5;
    }
    return 0;
}
