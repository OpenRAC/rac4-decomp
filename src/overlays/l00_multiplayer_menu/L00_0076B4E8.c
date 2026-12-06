#include "common.h"

extern char *func_0011A9EC(char *, char *);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015B548(s32 val);
extern s32 func_0015B558(void);
extern s32 func_01ED5118(u8 *obj, s32 arg1, s32 arg2);
extern void func_0015CE08(void);
extern u8 *D_002233A4;
extern u16 D_002217E0[];

/* Starts a request when the object is enabled and returns zero on failure. */
s32 func_L00_0076B4E8(u8 *arg0, s32 arg1, s32 arg2) {
    u8 req[0x3C];
    s32 ret = 1;

    if (arg0[0x4F8] != 0) {
        char *name = *(char **)(D_002233A4 + 0x64);
        s32 id;
        s32 value;
        s32 state;

        *(s32 *)(arg0 + 0x4F4) = arg2;
        arg0[0x4F0] = arg1;
        *(u16 *)req = D_002217E0[0];
        func_0011A9EC((char *)req + 0x15, name);

        id = *(s32 *)arg0;
        value = *(s32 *)(arg0 + 0x4F4);
        state = *(s32 *)(arg0 + 0x50C);
        arg0[0x500] = 1;
        *(s32 *)(req + 0x28) = id;
        *(s32 *)(req + 0x2C) = 1;
        *(s32 *)(req + 0x30) = state;
        *(s32 *)(req + 0x34) = value;
        *(s32 *)(req + 0x38) = arg1;
        *(s32 *)(arg0 + 0x504) = (s32)func_0012FEB0(func_0012E370(), 0x24000);
        func_0015B548(func_01ED5118(req, (s32)func_0015CE08, 0));
        if (func_0015B558() != 0) {
            ret = 0;
        }
    }
    return ret;
}
