/* NTSC-U: BYTES 3/172 (3 words differ).
 * The command halfword and its address use different registers.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_00771C70 nonmatching/l00_multiplayer_menu/func_L00_00771C70.c --diff
 */
#include "common.h"

typedef struct {
    u16 f0;
    u8 pad2[0x16];
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[8];
} Type1;

typedef struct {
    u8 f0;
    u8 pad1[7];
    u8 f8;
    u8 pad9[3];
    s32 fC;
    u8 pad10[0x4C];
    s32 f5C;
    s32 f60;
    s32 f64;
} Type2;

extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015B548(s32);
extern s32 func_0015B558(void);
extern void func_0015D290(void);
extern s32 func_01ED8078(u8 *, s32, s32);
extern u16 D_00221838[];

/* Submits a request for an active object and reports whether it started. */
s32 func_L00_00771C70(Type2 *obj, s32 arg1, s32 arg2, s32 arg3)
{
    Type1 request;
    s32 ok = 1;
    s32 saved;
    u16 command;

    if (obj->f0 != 0) {
        obj->f60 = arg2;
        obj->f5C = arg1;
        command = D_00221838[0];
        saved = obj->f64;
        obj->f8 = 1;
        request.f18 = arg1;
        request.f1C = arg2;
        request.f0 = command;
        request.f24 = saved;
        request.f20 = arg3;
        obj->fC = (s32)func_0012FEB0(func_0012E370(), 0x24000);
        func_0015B548(func_01ED8078((u8 *)&request, (s32)func_0015D290, 0));
        if (func_0015B558() != 0) {
            ok = 0;
        }
    }
    return ok;
}
