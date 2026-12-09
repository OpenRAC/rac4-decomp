#include "common.h"

extern void func_0011A9EC(void *, void *);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void func_0015B548(s32);
extern s32 func_0015B558(void);

extern s32 func_L00_00774650(u8 *, s32);
extern u16 D_00221808[];
extern u8 *D_002233A4;
extern s32 D_172160[];

extern s32 func_0011A518(void *, s32, s32);
extern u32 func_0011AB04(const char *);
extern void func_L00_005C1758(s32, s32, s32);
extern s32 func_01ED6CB8(void *, void (*)(void), s32);
extern void func_0015D128(void);

/* Submits the optional description and waits for the transfer result. */
s32 func_L00_0076E678(u8 *state, s32 value, const char *description, s32 option) {
    s32 request[49];
    u8 *session = D_002233A4;
    s32 ok, busy, result;
    func_0011A518(request, 0, sizeof(request));
    ok = 1;
    *(u16 *)request = D_00221808[0];
    func_0011A9EC((u8 *)request + 0x15, *(void **)(session + 0x64));
    request[10] = value;
    if (description != NULL) {
        func_L00_005C1758((s32)(request + 12), (s32)description, func_0011AB04(description));
    } else {
        ((u8 *)request)[0x30] = 0;
    }
    request[20] = option;
    state[2] = 1;
    session[0] = 1;
    busy = 1;
    *(s32 *)(session + 8) = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B548(func_01ED6CB8(request, func_0015D128, 0));
    while (state[2] != 0) {
        if (func_0015B558() != 0 || D_172160[0xB1] != 0) {
            *(s32 *)(session + 0x10) = 0x30;
            if (*(s32 *)(session + 0x14) == 0) {
                *(s32 *)(session + 0x14) = 0x30;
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
    state[2] = 0;
    result = *(s32 *)(state + 0x40);
    if (result == -0x3D2) {
        *(s32 *)(session + 0x10) = 10;
        if (*(s32 *)(session + 0x14) == 0) {
            *(s32 *)(session + 0x14) = 10;
        }
        ok = 0;
    } else if (result == -0x3B4) {
        D_172160[0x18E] = 2;
        ok = 0;
    }
    return ok;
}
