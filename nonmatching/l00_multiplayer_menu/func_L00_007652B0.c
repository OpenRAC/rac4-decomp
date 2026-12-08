/*
 * SIZE ours 484 / disc 488. Request setup and polling constants use different saved registers.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_007652B0 nonmatching/l00_multiplayer_menu/func_L00_007652B0.c --diff
 */
#include "common.h"

extern void func_0011A9EC(void *, void *);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void func_0015B548(s32);
extern s32 func_0015B558(void);

extern s32 func_L00_00774650(u8 *, s32);
extern u16 D_002217B8[];
extern u8 *D_002233A4;
extern s32 D_172160[];

extern s32 func_L00_0077BB60(s32, s32, s32);
extern void func_L00_005C1758(s32, s32, s32);
extern s32 func_01ED6910(void *, void (*)(void), s32);
extern void func_0015CB88(void);

/* Validates and submits two selections, then waits for their result. */
s32 func_L00_007652B0(u8 *state, s32 first, s32 second) {
    s32 request[27];
    u8 *session = D_002233A4;
    s32 validator = *(s32 *)(session + 0x68);
    s32 ok = 1;
    s32 busy = 1;
    if (func_L00_0077BB60(validator, first, 0) == 0 || func_L00_0077BB60(validator, second, 0) == 0) {
        *(s32 *)(session + 0x10) = 3;
        if (*(s32 *)(session + 0x14) == 0) {
            *(s32 *)(session + 0x14) = 3;
        }
        return 0;
    }
    *(u16 *)request = D_002217B8[0];
    func_0011A9EC((u8 *)request + 0x15, *(void **)(session + 0x64));
    request[10] = 1;
    func_L00_005C1758((s32)(request + 11), first, 0x20);
    func_L00_005C1758((s32)(request + 19), second, 0x20);
    state[0x29] = 1;
    session[0] = 1;
    *(s32 *)(session + 8) = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B548(func_01ED6910(request, func_0015CB88, 0));
    while (state[0x29] != 0) {
        if (func_0015B558() != 0 || D_172160[0xB1] != 0) {
            *(s32 *)(session + 0x10) = 0xC;
            if (*(s32 *)(session + 0x14) == 0) {
                *(s32 *)(session + 0x14) = 0xC;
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
    state[0x29] = 0;
    if (ok != 0) {
        s32 result = *(s32 *)(state + 0x48);
        if (result != 0) {
            s32 error = result == -0x3E7 ? 0xE : 0xC;
            *(s32 *)(session + 0x10) = error;
            if (*(s32 *)(session + 0x14) == 0) {
                *(s32 *)(session + 0x14) = error;
            }
            ok = 0;
        }
        if (ok != 0) {
            *(s32 *)(session + 0x14) = 0;
            *(s32 *)(session + 0x10) = 0;
        }
    }
    return ok;
}
