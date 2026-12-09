/*
 * BYTES 56/404 (21 words differ). The initial flag stores and callback argument setup shift the wait-loop entry.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_007690F8 nonmatching/l00_multiplayer_menu/func_L00_007690F8.c --diff
 */
#include "common.h"

extern void func_0011A9EC(void *, void *);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void func_0015B548(s32);
extern s32 func_0015B558(void);
extern s32 func_01ED4D18(void *, void (*)(void), s32);
extern void func_0015CF70(void);
extern s32 func_L00_00774650(u8 *, s32);
extern u16 D_002217E0[];
extern u8 *D_002233A4;
extern s32 D_172160[];

extern s32 func_L00_0076A658(u8 *);
/* Sends the menu request, polls for completion, and handles its result. */
s32 func_L00_007690F8(u8 *state, s32 value) {
    s32 request[12];
    u8 *session = D_002233A4;
    void *name = *(void **)(session + 0x64);
    s32 ok = 1;
    s32 busy;
    s32 result;

    *(u16 *)request = D_002217E0[0];
    func_0011A9EC((u8 *)request + 0x15, name);
    request[10] = value;

    busy = 1;
    state[0xC0] = 1;
    session[0] = 1;
    *(s32 *)(session + 8) = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B548(func_01ED4D18(request, func_0015CF70, 0));
    while (state[0xC0] != 0) {
        if (func_0015B558() != 0 || D_172160[0xB1] != 0) {
            *(s32 *)(session + 0x10) = 0x1A;
            if (*(s32 *)(session + 0x14) == 0) {
                *(s32 *)(session + 0x14) = 0x1A;
            }
            ok = 0;
            break;
        }
        session[0x1C] = busy;
        func_0015A050();
        session[0x1C] = 0;
        if (func_L00_00774650(session, 1) == 0) {
            ok = 0;
            break;
        }
    }
    session[0] = 0;
    state[0xC0] = 0;
    if (ok != 0) {
        result = *(s32 *)(state + 0xC4);
        if (result == -0x3DE) {
            result = 0x23;
        } else if (result != 0) {
            result = 0x1A;
        } else {
            goto complete;
        }
        *(s32 *)(session + 0x10) = result;
        if (*(s32 *)(session + 0x14) == 0) {
            *(s32 *)(session + 0x14) = result;
        }
        ok = 0;
complete:
        if (ok != 0 && state[0x440] != 0 && state[0x448] == 0) {
            ok = func_L00_0076A658(state);
        }
    }
    return ok;
}
