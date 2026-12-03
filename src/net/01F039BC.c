/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_0011A8A0(const char *, const char *);
extern s32 func_01EE394C(s32 *arg0);
extern s32 func_01EE3A18(void *arg0, const u8 *arg1);
extern void **func_01EFF990(void);
extern void func_01F0C090(char *arg0, s32 arg1);
extern s32 D_0019DF78[];
extern u8 D_0019DFA8[];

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
Obj *func_01F039BC(s32 arg0, s32 *arg1, Obj **arg2) {
    VT **o;
    char *name;
    char *key;
    s32 i;

    if (arg1 == 0) {
        func_01F0C090((char *)D_0019DF78, 0x60);
    }
    if (arg2 == 0) {
        func_01F0C090((char *)D_0019DF78, 0x61);
    }
    o = (VT **)func_01EFF990();
    while ((*o)->f18(o, arg1) == 0) {
        arg1 = (s32 *)func_01EE394C(arg1);
        if (arg1 == 0) {
            func_01F0C090((char *)D_0019DF78, 0x6E);
        }
    }
    key = (char *)func_01EE3A18(arg1, D_0019DFA8);
    if (key == 0) {
        func_01F0C090((char *)D_0019DF78, 0x74);
    }
    for (i = 0; i < 0x100; i++) {
        if (arg2[i] != 0) {
            name = arg2[i]->fB0->f3C(arg2[i]);
            if (name == 0) {
                func_01F0C090((char *)D_0019DF78, 0x7B);
            }
            if (func_0011A8A0(name, key) == 0) {
                return arg2[i];
            }
        }
    }
    return 0;
}
