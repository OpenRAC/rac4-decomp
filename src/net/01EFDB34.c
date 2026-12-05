/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_0011A8A0(const char *, const char *);
extern s32 func_01EE394C(s32 *arg0);
extern s32 func_01EE3A18(void *arg0, const u8 *arg1);
extern void **func_01EFF990(void);
extern void func_01F0C090(char *arg0, s32 arg1);
extern char D_0019D858[];
extern u8 D_0019D8B0[];

typedef struct VT {
    char pad[0x18];
    s32 (*f18)(void *, s32 *);
} VT;
typedef struct VT2 {
    char pad[0x3C];
    char *(*f3C)(void *);
} VT2;
typedef struct Obj {
    char pad[0xB0];
    VT2 *fB0;
} Obj;

/* Finds the entry in a table of 256 objects whose name matches the one looked up from arg1. */
Obj *func_01EFDB34(s32 arg0, s32 *arg1, Obj **arg2) {
    VT **o;
    char *name;
    char *key;
    s32 i;

    if (arg1 == 0) {
        func_01F0C090(D_0019D858, 0xB0);
    }
    if (arg2 == 0) {
        func_01F0C090(D_0019D858, 0xB1);
    }
    o = (VT **)func_01EFF990();
    while ((*o)->f18(o, arg1) == 0) {
        arg1 = (s32 *)func_01EE394C(arg1);
        if (arg1 == 0) {
            func_01F0C090(D_0019D858, 0xBE);
        }
    }
    key = (char *)func_01EE3A18(arg1, D_0019D8B0);
    if (key == 0) {
        func_01F0C090(D_0019D858, 0xC4);
    }
    for (i = 0; i < 0x100; i++) {
        if (arg2[i] != 0) {
            name = arg2[i]->fB0->f3C(arg2[i]);
            if (name == 0) {
                func_01F0C090(D_0019D858, 0xCB);
            }
            if (func_0011A8A0(name, key) == 0) {
                return arg2[i];
            }
        }
    }
    return 0;
}
