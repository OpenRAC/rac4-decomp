/*
 * SIZE ours 420 / disc 428. The in-progress flag value is reused instead of being materialized again, and the wait-loop alignment differs.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_007685D8 nonmatching/l00_multiplayer_menu/func_L00_007685D8.c --diff
 */
#include "common.h"

extern void func_0011A9EC(void *, void *);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void func_0015B548(s32);
extern s32 func_0015B558(void);
extern s32 func_01ED4E98(void *, void (*)(void), s32);
extern void func_0015D088(void);
extern s32 func_L00_00774650(u8 *, s32);
extern u16 D_002217E0[];
extern u8 *D_002233A4;
extern s32 D_172160[];
extern void func_L00_005C1758(s32, s32, s32);
extern s32 func_L00_00769DE0(void *);
/* Sends the menu request, polls for completion, and handles its result. */
s32 func_L00_007685D8(u8 *state, s32 value, s32 payload) {
    s32 request[61];
    u8 *session = D_002233A4;
    void *name = *(void **)(session + 0x64);
    s32 ok = 1;
    s32 busy;
    s32 result;

    *(u16 *)request = D_002217E0[0];
    func_0011A9EC((u8 *)request + 0x15, name);
    request[10] = value;
    func_L00_005C1758((s32)(request + 11), payload, 0xC8);
    busy = 1;
    state[0x80] = 1;
    session[0] = 1;
    *(s32 *)(session + 8) = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B548(func_01ED4E98(request, func_0015D088, 0));
    while (state[0x80] != 0) {
        if (func_0015B558() != 0 || D_172160[0xB1] != 0) {
            *(s32 *)(session + 0x10) = 0x1E;
            if (*(s32 *)(session + 0x14) == 0) {
                *(s32 *)(session + 0x14) = 0x1E;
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
    state[0x80] = 0;
    if (ok != 0) {
        result = *(s32 *)(state + 0x84);
        if (result == -0x3DE) {
            result = 0x23;
        } else if (result != 0) {
            result = 0x1E;
        } else {
            goto complete;
        }
        *(s32 *)(session + 0x10) = result;
        if (*(s32 *)(session + 0x14) == 0) {
            *(s32 *)(session + 0x14) = result;
        }
        ok = 0;
complete:
        if (ok != 0 && state[0x408] != 0 && state[0x410] == 0) {
            ok = func_L00_00769DE0(state);
        }
    }
    return ok;
}
