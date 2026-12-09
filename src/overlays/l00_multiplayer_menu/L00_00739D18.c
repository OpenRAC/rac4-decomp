#include "common.h"

extern s32 func_0011AB04(u8 *arg0);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern void func_00739E80(void *arg0, s32 arg1, s32 arg2);
extern s32 func_L00_005C9F50(s32 arg0);
extern s32 func_L00_00719A28(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7);
extern s32 func_L00_00719B80(u8 *arg0, u8 *arg1, u8 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8);
extern void *func_L00_00776AB8(u8 *arg0, s32 arg1);
extern void func_L00_00719EE8(void);
extern void *D_00220D14;
extern u8 D_002210F0[];
extern void *D_002233A4;

/* Runs the object's pending step: calls its method at +0x140, updates the slot, and on a hit calls the helpers or reports text 0x1175. */
void func_L00_00739D18(u8 *arg0) {
    u8 sp10[16];
    u8 sp20[0x50];
    u8 *obj;
    void *vt;
    void *tmp;
    void *owner;
    f32 f;
    f32 neg;
    s32 t;

    neg = -1.0f;
    ((void (**)(void *))(*(u8 **)((u8 *)arg0 + 0x58) + 0x140))[0](arg0);
    f = *(f32 *)(arg0 + 0xE64);
    sp10[0] = 0;
    obj = *(u8 **)((u8 *)D_00220D14 + 0x100);
    if (f != neg) {
        vt = *(void **)(obj + 0x58);
        ((void (*)(void *, f32, f32))*(void **)((u8 *)vt + 0x2C))(obj, f, *(f32 *)(arg0 + 0xE68));
    }
    owner = D_00220D14;
    t = func_L00_00719B80((u8 *)owner, D_002210F0, sp10, 0, 0xF, 0, 0, (s32)func_L00_00719EE8, 1);
    *(f32 *)(obj + 0x264) = neg;
    *(f32 *)(obj + 0x260) = neg;
    if (t != 2 && func_0011AB04(sp10) != 0) {
        tmp = func_L00_00776AB8(*(u8 **)((u8 *)D_002233A4 + 0x5C), sp10);
        if (tmp != 0) {
            if (*(s32 *)((u8 *)tmp + 0x48) >= 0) {
                func_00739E80(arg0, *(s32 *)((u8 *)tmp + 0x48), (s32)sp10);
                return;
            }
        }
        func_0011D920((s8 *)sp20, (s8 *)func_L00_005C9F50(0x1175), (s8 *)sp10);
        func_L00_00719A28(D_00220D14, (s32)D_002210F0, (s32)sp20, 4, (s32)func_L00_00719EE8, 0, 0, 0.6f);
    }
}
