#include "common.h"

extern char *func_0011A9EC(char *, char *);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015B548(s32);
extern s32 func_0015B558(void);
extern s32 func_01ED4C18(u8 *, s32, s32);
extern void func_0015CED0(void);
extern u16 D_002217E0[];
extern u8 *D_002233A4;

/* Starts the request if enabled and reports whether it was accepted. */
s32 func_L00_0076A658(u8 *state) {
    s32 request[12];
    s32 ok = 1;
    if (state[0x440] != 0) {
        char *name = *(char **)(D_002233A4 + 0x64);
        *(u16 *)request = D_002217E0[0];
        func_0011A9EC((char *)request + 0x15, name);
        state[0x448] = 1;
        request[10] = 1;
        request[11] = *(s32 *)(state + 0x454);
        *(s32 *)(state + 0x44C) = (s32)func_0012FEB0(func_0012E370(), 0x24000);
        func_0015B548(func_01ED4C18((u8 *)request, (s32)func_0015CED0, 0));
        if (func_0015B558() != 0) {
            ok = 0;
        }
    }
    return ok;
}
