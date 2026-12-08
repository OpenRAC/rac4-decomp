/*
 * SIZE ours 512 / disc 524. Request setup and selection update use different saved registers and branch scheduling.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_00767A50 nonmatching/l00_multiplayer_menu/func_L00_00767A50.c --diff
 */
#include "common.h"

extern void func_0011A9EC(void *, void *);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void func_0015B548(s32);
extern s32 func_0015B558(void);

extern s32 func_L00_00774650(u8 *, s32);
extern u16 D_002217E0[];
extern u8 *D_002233A4;
extern s32 D_172160[];

extern s32 func_01ED5198(void *, void (*)(void), s32);
extern void func_0015CDE0(void);
extern void func_0015B568(void);
extern char *func_0011AFC8(char *, char *, s32);
extern u8 *func_L00_007766E8(s32, s32);

/* Requests menu details and updates the active selection after it completes. */
s32 func_L00_00767A50(u8 *state, s32 refresh) {
    s32 request[12];
    u8 *session = D_002233A4;
    u8 *menu = (u8 *)D_172160;
    s32 ok = 1;
    s32 busy = 1;
    *(u16 *)request = D_002217E0[0];
    func_0011A9EC((u8 *)request + 0x15, *(void **)(session + 0x64));
    request[10] = 1;
    request[11] = 1;
    state[0x58] = 1;
    session[0] = 1;
    *(s32 *)(session + 8) = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B548(func_01ED5198(request, func_0015CDE0, 0));
    while (state[0x58] != 0) {
        if (func_0015B558() != 0 || D_172160[0xB1] != 0) {
            *(s32 *)(session + 0x10) = 0x14;
            if (*(s32 *)(session + 0x14) == 0) {
                *(s32 *)(session + 0x14) = 0x14;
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
    state[0x58] = 0;
    if (*(u32 *)(state + 0x5C) >= 2) {
        *(s32 *)(session + 0x10) = 0x14;
        if (*(s32 *)(session + 0x14) == 0) {
            *(s32 *)(session + 0x14) = 0x14;
        }
        ok = 0;
    }
    if (ok != 0) {
        s32 selected;
        func_0011AFC8((char *)menu + 0x144, (char *)state + 0x2C, 4);
        menu[0x148] = 0;
        selected = *(s32 *)state;
        if (selected == -1) {
            menu[0x144] = 0;
        }
        if (*(s32 *)(menu + 0x184) != selected || menu[0x181] != state[0x30] || refresh != 0) {
            *(s32 *)(menu + 0x184) = selected;
            menu[0x181] = state[0x30];
            func_0015B568();
        }
        if (state[0x30] != 0) {
            state[0x31] = 1;
        } else {
            u8 *entry = func_L00_007766E8(*(s32 *)(D_002233A4 + 0x5C), *(s32 *)(state + 0x34));
            state[0x31] = entry != NULL && *(s32 *)(entry + 0x40) != 0;
        }
    }
    return ok;
}
