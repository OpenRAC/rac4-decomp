/* cflags: @ee296 -Os -G0 -mno-split-addresses */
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
extern u8 D_0019B160[];

/* Dispatches on the code from func_01EEC260 to one of the handlers; returns 1 only for the code that sets it. */
s32 func_01EE5978(void **arg0)
{
    s32 var_s1;
    s32 temp_v0;

    var_s1 = 0;
    temp_v0 = func_01EEC260(arg0);
    switch (temp_v0) {
    case 0:
        func_01F0C090((char *)D_0019B160, 0x278);
        break;
    case 0x7FFFFFFF:
        func_01F0C090((char *)D_0019B160, 0x27B);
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
    case 0xA:
        func_01EEBB48(arg0);
        break;
    case 0xB:
        func_01EEBC38((s32)arg0);
        break;
    case 0xC:
        func_01EEB9CC((s32)arg0);
        break;
    case 0xD:
        func_01EEB9E8(arg0);
        break;
    case 7:
        ((void (*)(void *))*(void **)((u8 *)*arg0 + 0x64))(arg0);
        break;
    case 4:
        func_01EEBE54(arg0);
        break;
    case 8:
        ((void (*)(void *))*(void **)((u8 *)*arg0 + 0x68))(arg0);
        break;
    case 9:
        ((void (*)(void *))*(void **)((u8 *)*arg0 + 0x6C))(arg0);
        break;
    }
    return var_s1;
}
