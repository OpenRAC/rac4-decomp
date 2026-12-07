/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    void *f0;
    s32 f4;
    s32 f8;
    s32 fC;
    f32 f10;
    s32 f14;
    void *f18;
    s32 f1C;
};

typedef struct Type2 Type2;
struct Type2 {
    u8 pad0[0xB8];
    s32 fB8;
    u8 padBC[0x14];
    Type1 *fD0;
    u8 padD4[0x8];
    f32 fDC;
    u8 padE0[0x44];
    s32 f124;
};

extern s32 func_01EEE13C(void);
extern Type1 *func_01EF04A4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, char *arg4);
extern void func_01F02880(Type2 *arg0, void *arg1);
extern s32 func_01EE3AC0(void *arg0);
extern void func_01F0C090(char *arg0, s32 arg1);
extern s32 func_01EE3960(void *arg0);
extern s32 func_01EE3A98(void *arg0);
extern s32 func_0011A8A0(void *arg0, const u8 *arg1);
extern s32 func_01F026E8(Type2 *arg0, void *arg1);
extern s32 func_01EE38EC(s32 *arg0);
extern char D_0019DC20[];
extern u8 D_0019DF38__pal[];

/* Allocates arg0's column table, fills its defaults, then reads every "COLUMN" child element of arg1. */
s32 func_01F025D0(Type2 *arg0, void *arg1) {
    Type1 *p;
    s32 i;
    s32 node;
    s32 name;

    p = func_01EF04A4(func_01EEE13C(), arg0->fB8 << 5, 0, 0x4D5, D_0019DC20);
    arg0->fD0 = p;
    for (i = 0; i < arg0->fB8; i++) {
        p->f1C = arg0->f124;
        p->f10 = arg0->fDC;
        p->f0 = 0;
        p->f18 = 0;
        p++;
    }
    func_01F02880(arg0, arg1);
    if (func_01EE3AC0(arg1) == 0) {
        func_01F0C090(D_0019DC20, 0x4E3);
    }
    for (node = func_01EE3960(arg1); node != 0; node = func_01EE38EC((s32 *)node)) {
        name = func_01EE3A98((void *)node);
        if (name != 0 && func_0011A8A0((void *)name, D_0019DF38__pal) == 0) {
            func_01F026E8(arg0, (void *)node);
        }
    }
    return 1;
}
