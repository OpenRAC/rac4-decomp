/* PAL SCES_532.85 near miss.
 * BYTES 8/172. The command halfword and the saved fourth request field differ in register allocation and scheduling.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00776C80 nonmatching/pal/l00_multiplayer_menu/func_L00_00776C80.c --diff
 */
#include "common.h"

typedef struct {
    u8 active;
    u8 pad01[7];
    u8 pending;
    u8 pad09[3];
    s32 timeout;
    u8 pad10[0x4C];
    s32 f5C;
    s32 f60;
    s32 f64;
} MenuRequestState;

typedef struct {
    u16 command;
    u8 pad02[0x16];
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} MenuRequest;

extern u16 D_002218F8[];
extern s32 func_0012E370(void);
extern s64 func_0012FEB0(s64, s64);
extern void func_0015D2A0(void);
extern s32 func_01ED8078(u8 *, s32, s32);
extern void func_0015B558(s32);
extern s32 func_0015B568(void);

s32 func_L00_00776C80(MenuRequestState *state, s32 arg1, s32 arg2, s32 arg3)
{
    MenuRequest request;
    s32 result = 1;
    s32 saved;
    u16 command;

    if (state->active != 0) {
        state->f60 = arg2;
        state->f5C = arg1;
        saved = state->f64;
        command = D_002218F8[0];
        state->pending = 1;
        request.f18 = arg1;
        request.f1C = arg2;
        request.f24 = saved;
        request.command = command;
        request.f20 = arg3;
        state->timeout = (s32)func_0012FEB0(func_0012E370(), 0x24000);
        func_0015B558(func_01ED8078((u8 *)&request, (s32)func_0015D2A0, 0));
        if (func_0015B568() != 0) {
            result = 0;
        }
    }
    return result;
}
