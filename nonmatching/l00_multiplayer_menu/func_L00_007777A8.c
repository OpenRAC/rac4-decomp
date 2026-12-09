/* NTSC-U: SIZE ours 500 / disc 520.
 * The polling and follow-up paths have a shorter register-save and branch layout.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_007777A8 nonmatching/l00_multiplayer_menu/func_L00_007777A8.c --diff
 */
#include "common.h"

typedef struct {
    u16 f0;
    u8 pad2[0x13];
    u8 f15[0x13];
    s32 f28;
    u8 f2C[0x20];
} Type1;

extern u8 *D_002233A4;
extern u8 D_172160[];
extern u16 D_00221880[];
extern s32 func_0011A9EC(void *, void *);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void func_0015B548(s32);
extern s32 func_0015B558(void);
extern void func_0015D3A8(void);
extern s32 func_01ED6DB0(u8 *, s32, s32);
extern void func_L00_005C1758(s32, s32, s32);
extern s32 func_L00_00774650(u8 *, s32);
extern s32 func_L00_0077A178(void *);
extern s32 func_L00_00779E38(void *, void *, s32);

/* Selects a record and updates the saved selection after the reply is processed. */
s32 func_L00_007777A8(u8 *obj, s32 selection, u8 *text, s32 arg3)
{
    Type1 request;
    u8 *ctx = D_002233A4;
    u8 *name = *(u8 **)(ctx + 0x64);
    u8 *state;
    s32 ok;
    s32 code;
    s32 error;

    request.f0 = D_00221880[0];
    func_0011A9EC(request.f15, name);
    request.f28 = selection;
    if (text != NULL) {
        func_L00_005C1758((s32)request.f2C, (s32)text, sizeof(request.f2C));
    } else {
        request.f2C[0] = 0;
    }
    state = D_172160;
    obj[4] = 1;
    ctx[0] = 1;
    ok = 1;
    *(s32 *)(ctx + 8) = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B548(func_01ED6DB0((u8 *)&request, (s32)func_0015D3A8, 0));
    while (obj[4] != 0) {
        if (func_0015B558() != 0 || *(s32 *)(state + 0x2C4) != 0) {
            *(s32 *)(ctx + 0x10) = 0x4C;
            if (*(s32 *)(ctx + 0x14) == 0) {
                *(s32 *)(ctx + 0x14) = 0x4C;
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
    obj[4] = 0;
    if (ok != 0) {
        code = *(s32 *)(obj + 0x20);
        if (code == -989 || code == -985) {
            error = 0x4D;
        } else if (code != 0) {
            error = 0x4C;
        } else {
            goto followup;
        }
        *(s32 *)(ctx + 0x10) = error;
        if (*(s32 *)(ctx + 0x14) == 0) {
            *(s32 *)(ctx + 0x14) = error;
        }
        ok = 0;
    }
followup:
    if (ok != 0) {
        ok = func_L00_0077A178(name);
        if (ok != 0) {
            ok = func_L00_00779E38(name, obj + 0x24, arg3);
        }
    }
    *(s32 *)obj = ok != 0 ? selection : -1;
    *(s32 *)(D_172160 + 0x128) = *(s32 *)obj;
    return ok;
}
