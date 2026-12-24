/* Not matching yet: SIZE ours 528 / disc 540 (tools/try_func.py func_01EEC268 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_01EEC260(void *arg0);
extern s32 func_01EEB9CC(s32 a0);
extern void func_01EEB9E8(void *);
extern void func_01EEBB48(void *);
extern s32 func_01EEBC38(s32 a0);
extern void func_01EEBC70(void *);
extern void func_01EEBD30(void *);
extern s32 func_01EEBDA0(s32 a0);
extern void func_01EEBDBC(void);
extern void func_01EEBDD4(void *);
extern void func_01EEBE54(void *);
extern void func_01F0C090(char *, s32);
extern u8 D_0019B8F0[];

/* Dispatches on the code from func_01EEC260 to one of the handlers; returns 1 only for the code that sets it. */
s32 func_01EEC268(void **arg0)
{
    s32 var_s1;
    s32 temp_v0;

    var_s1 = 0;
    temp_v0 = func_01EEC260(arg0);
    switch (temp_v0) {
    case 8:
        func_01F0C090((char *)D_0019B8F0, 0x662);
        break;
    case 4:
        func_01EEBE54(arg0);
        break;
    case 1:
        func_01EEBDA0((s32)arg0);
        break;
    case 2:
        var_s1 = 1;
        ((void (*)(void *))func_01EEBDBC)(arg0);
        break;
    case 3:
        func_01EEBDD4(arg0);
        break;
    case 5:
        func_01EEBC70(arg0);
        break;
    case 6:
        func_01EEBD30(arg0);
        break;
    case 10:
        func_01EEBB48(arg0);
        break;
    case 11:
        func_01EEBC38((s32)arg0);
        break;
    case 12:
        func_01EEB9CC((s32)arg0);
        break;
    case 13:
        func_01EEB9E8(arg0);
        break;
    case 0:
        func_01F0C090((char *)D_0019B8F0, 0x65C);
        break;
    case 7:
        func_01F0C090((char *)D_0019B8F0, 0x65F);
        break;
    case 9:
        func_01F0C090((char *)D_0019B8F0, 0x665);
        break;
    case 0x7FFFFFFF:
        func_01F0C090((char *)D_0019B8F0, 0x668);
        break;
    default:
        func_01F0C090((char *)D_0019B8F0, 0x66B);
        break;
    }
    return var_s1;
}
