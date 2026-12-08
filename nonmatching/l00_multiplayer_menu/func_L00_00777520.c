/* NTSC-U: SIZE ours 552 / disc 560.
 * The request field stores and polling branch layout still differ.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_00777520 nonmatching/l00_multiplayer_menu/func_L00_00777520.c --diff
 */
#include "common.h"

typedef struct {
    u16 f0;
    u8 pad2[0x13];
    u8 f15[0x13];
    s32 f28;
    s32 f2C;
    u8 f30[0x40];
    u8 f70[0x20];
    s32 f90[5];
} Type1;

extern u8 *D_002233A4;
extern u8 D_172160[];
extern u16 D_00221880[];
extern void *func_0011A518(void *, s32, s32);
extern s32 func_0011A9EC(void *, void *);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 func_00146D10(void);
extern void func_0015A050(void);
extern void func_0015B548(s32);
extern s32 func_0015B558(void);
extern void func_0015D358(void);
extern s32 func_01ED6C30(u8 *, s32, s32);
extern void func_L00_005C1758(s32, s32, s32);
extern s32 func_L00_00774650(u8 *, s32);

/* Sends the record, waits for completion and returns the reply word if requested. */
s32 func_L00_00777520(u8 *obj, u8 *record, s32 *reply)
{
    Type1 request;
    u8 *ctx = D_002233A4;
    u8 *name = *(u8 **)(ctx + 0x64);
    u8 *state;
    s32 error;
    s32 code;
    s32 ok = 1;

    func_0011A518(&request, 0, sizeof(request));
    request.f0 = D_00221880[0];
    func_0011A9EC(request.f15, name);
    request.f28 = func_00146D10();
    request.f2C = *(s32 *)(record + 0x60);
    request.f90[0] = *(s32 *)(record + 0x64);
    request.f90[1] = *(s32 *)(record + 0x68);
    request.f90[2] = *(s32 *)(record + 0x6C);
    request.f90[3] = *(s32 *)(record + 0x70);
    request.f90[4] = *(s32 *)(record + 0x74);
    func_L00_005C1758((s32)request.f30, (s32)record, 0x40);
    func_L00_005C1758((s32)request.f70, (s32)(record + 0x40), 0x20);

    obj[0xC0] = 1;
    ctx[0] = 1;
    *(s32 *)(ctx + 8) = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B548(func_01ED6C30((u8 *)&request, (s32)func_0015D358, 0));
    state = D_172160;
    while (obj[0xC0] != 0) {
        if (func_0015B558() != 0 || *(s32 *)(state + 0x2C4) != 0) {
            *(s32 *)(ctx + 0x10) = 0x4A;
            if (*(s32 *)(ctx + 0x14) == 0) {
                *(s32 *)(ctx + 0x14) = 0x4A;
            }
            ok = 0;
            break;
        }
        ctx[0x1C] = 1;
        func_0015A050();
        ctx[0x1C] = 0;
        if (func_L00_00774650(ctx, 1) == 0) {
            ok = 0;
            break;
        }
    }
    ctx[0] = 0;
    obj[0xC0] = 0;
    if (ok != 0) {
        code = *(s32 *)(obj + 0xDC);
        if (code == -989) {
            error = 0x4B;
        } else if (code != 3 && code != 0 &&
                   (*(s32 *)(record + 0x64) != 6 || code != -974)) {
            error = 0x4A;
        } else {
            goto output;
        }
        *(s32 *)(ctx + 0x10) = error;
        if (*(s32 *)(ctx + 0x14) == 0) {
            *(s32 *)(ctx + 0x14) = error;
        }
        ok = 0;
    }
output:
    if (reply != NULL) {
        *reply = (ok != 0 || *(s32 *)(obj + 0xDC) == -974) ?
            *(s32 *)(obj + 0xE0) : -1;
    }
    return ok;
}
