/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad[0x468];
    s32 f468;
} Type1;

typedef struct {
    u8 pad0[0x18];
    s32 (*f18)(Type1 *);
    u8 pad1C[4];
    s32 (*f20)(Type1 *, u16);
    u8 pad24[4];
    s32 (*f28)(Type1 *);
    u8 pad2C[0x38];
    s32 (*f64)(Type1 *, u16);
} Type2;

extern void func_01EA21A0(Type1 *, s32, s32, s32, s32);
extern Type2 *D_00167F30;

/* Dispatches state-2 or general callbacks on D_00167F30 and func_01EA21A0 based on arg0 and arg2. */
void func_01EA4F68(u16 arg0, s32 arg1, s32 arg2, Type1 *arg3) {
    if (arg3 == NULL) {
        return;
    }
    if (arg3->f468 == 2) {
        if (arg2 == 0 && arg0 != 0xFFFE) {
            func_01EA21A0(arg3, arg0, 1, arg1, 0);
            if (D_00167F30 != NULL && D_00167F30->f18(arg3) != 0) {
                D_00167F30->f20(arg3, arg0);
            }
        } else {
            func_01EA21A0(arg3, 0x100, 0, 0, 1);
        }
    } else {
        if (D_00167F30 != NULL && D_00167F30->f18(arg3) != 0) {
            if (arg2 == 0 && arg0 != 0xFFFE) {
                D_00167F30->f20(arg3, arg0);
            } else {
                D_00167F30->f28(arg3);
                D_00167F30->f64(arg3, 0xFFFE);
            }
        }
    }
}
