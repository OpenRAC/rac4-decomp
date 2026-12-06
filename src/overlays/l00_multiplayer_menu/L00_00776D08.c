#include "common.h"

extern char *func_0011A9EC(char *, char *);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void func_0015B548(s32 val);
extern s32 func_0015B558(void);
extern s32 func_01ED79D8(void *, void (*)(void), s32);
extern void func_0015CBD8(void);
extern void func_L00_005C1758(s32 a0, s32 a1, s32 a2);
extern s32 func_L00_00774650(u8 *arg0, s32 arg1);
extern u16 D_00221878[];
extern s32 D_002233A4;
extern u8 D_172160[];

typedef struct {
    u16 f0;
    u8 pad2[0x13];
    char f15[0x11];
    char f26[0x20];
    u8 pad46[0xA];
} Type1;

/* Starts a menu request, pumps it until completion, and returns its reply buffer on success. */
u8 *func_L00_00776D08(u8 *arg0, s32 arg1) {
    Type1 request;
    u8 *ctx;
    u8 *profile;
    s32 ok;
    s32 code;
    u8 *result;
    char *name;

    ctx = (u8 *)D_002233A4;
    name = *(char **)(ctx + 0x64);
    request.f0 = D_00221878[0];
    func_0011A9EC(request.f15, name);
    func_L00_005C1758((s32)request.f26, arg1, 0x20);
    arg0[0x1C0] = 1;
    ctx[0] = 1;
    *(s32 *)(ctx + 8) = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B548(func_01ED79D8(&request, func_0015CBD8, 0));
    profile = D_172160;
    ok = 1;
    while (arg0[0x1C0] != 0) {
        if (func_0015B558() != 0 || *(s32 *)(profile + 0x2C4) != 0) {
            *(s32 *)(ctx + 0x10) = 0x48;
            if (*(s32 *)(ctx + 0x14) == 0) {
                *(s32 *)(ctx + 0x14) = 0x48;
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
    arg0[0x1C0] = 0;
    result = 0;
    if (ok != 0) {
        code = *(s32 *)(arg0 + 0x1E0);
        if (code == -0x3DD) {
            code = 0x47;
        } else if (code != 0) {
            code = 0x48;
        } else {
            goto done;
        }
        *(s32 *)(ctx + 0x10) = code;
        if (*(s32 *)(ctx + 0x14) == 0) {
            *(s32 *)(ctx + 0x14) = code;
        }
        ok = 0;
    done:
        result = ok ? arg0 + 0x1C4 : 0;
    }
    return result;
}
