/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern u32 func_01EED8A4(s32, s32, s32);
extern s32 func_01EEE2DC(void);
extern s32 func_01EEE39C(void);
extern void *func_01EF33D4(s8 *arg0, u8 *arg1);
extern s32 func_01EF3DF4(void *arg0);
extern s32 func_01EF3DFC(s32 arg0);
extern s32 func_01EF4504(void *, u8 *, void **, s32, s32);
extern void func_01F0C090(char *arg0, s32 arg1);
extern s32 D_0019C8A0[];
extern s32 D_0019C8B0[];

typedef struct Vt {
    u8 pad0[0xC];
    void (*fC)(void *, s32, void *);
    u8 pad10[0x8];
    void (*f18)(void *, s32);
    u8 pad1C[0xC];
    s32 (*f28)(void *);
    u8 pad2C[0xC];
    s32 (*f38)(void *);
    u8 pad3C[0x4];
    void (*f40)(void *);
    u8 pad44[0x34];
    void (*f78)(void *, s32, s32);
} Vt;

typedef struct Obj {
    u8 pad0[0xB0];
    Vt *vB0;
} Obj;

typedef struct Itf {
    Vt *v0;
} Itf;

/* Resolves the target for the request in arg1 and dispatches it through the object vtables. */
s32 func_01EF4188(void *arg0, u8 *arg1, void **arg2, s32 arg3, s32 arg4)
{
    s32 var_s0;
    s32 var_s2;
    s32 var_s6;
    void *var_s3;
    s32 var_v0;
    s32 temp_s0;
    u8 temp_v1;
    void *temp_v1_2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;

    var_s6 = 0;
    if (func_01EED8A4((s32)arg1, 0x11, 0) != 0 || *arg1 == 0x81) {
        var_s0 = 0;
    } else if (func_01EED8A4((s32)arg1, 0x11, 1) != 0 || *arg1 == 0x82) {
        var_s0 = 1;
    } else if (*arg1 == 0x88) {
        var_s0 = 1;
    } else if (func_01EED8A4((s32)arg1, 0x11, 3) != 0 || *arg1 == 0x84) {
        var_s0 = 3;
    } else if ((var_v0 = func_01EED8A4((s32)arg1, 0x11, 2)) != 0 || *arg1 == 0x83) {
        var_s0 = 2;
    } else {
        return var_v0;
    }

block_17:
    var_s3 = NULL;
    temp_v1_2 = (void *)func_01EF3DFC((s32)arg0);
    var_s2 = 0;
    switch (var_s0) {
    case 0:
        var_s2 = *(s32 *)((u8 *)temp_v1_2 + 0x0);
        break;
    case 1:
        var_s2 = *(s32 *)((u8 *)temp_v1_2 + 0x4);
        break;
    case 2:
        var_s2 = *(s32 *)((u8 *)temp_v1_2 + 0x8);
        break;
    case 3:
        var_s2 = *(s32 *)((u8 *)temp_v1_2 + 0xC);
        break;
    default:
        func_01F0C090((char *)D_0019C8A0, 0xB0);
        break;
    }
    if (var_s2 != 0) {
        var_s3 = func_01EF33D4((s8 *)var_s2, (u8 *)arg4);
        if (var_s3 != NULL) {
            if (((Obj *)var_s3)->vB0->f28(var_s3) == 0
                || func_01EF3DF4(var_s3) == 0) {
                func_01EF3DFC((s32)var_s3);
            } else {
                var_s6 = 1;
            }
        } else {
            func_01F0C090((char *)D_0019C8A0, 0xCE);
        }
    }
    if (var_s6 != 0) {
        ((Obj *)arg0)->vB0->f18(arg0, 0);
        ((Obj *)var_s3)->vB0->f18(var_s3, 1);
        if (var_s3 != arg0) {
            temp_v0 = (void *)func_01EEE39C();
            ((void (*)(void *, s32, void *))*(u32 *)((u8 *)*(u32 *)temp_v0 + 0xC))(temp_v0, 0, D_0019C8B0);
        } else {
            temp_v0_2 = (void *)func_01EEE39C();
            ((void (*)(void *, s32, void *))*(u32 *)((u8 *)*(u32 *)temp_v0_2 + 0xC))(temp_v0_2, 6, D_0019C8B0);
        }
        temp_s0 = ((Obj *)arg0)->vB0->f38(arg0);
        ((Itf *)arg2)->v0->f78(
            arg2, temp_s0,
            ((Obj *)var_s3)->vB0->f38(var_s3));
    } else {
        var_s6 = func_01EF4504(arg0, arg1, arg2, arg3, arg4);
    }
    var_v0 = var_s6;
    if (var_s6 != 0) {
        temp_v0_3 = (void *)func_01EEE2DC();
        ((void (*)(void *))*(u32 *)((u8 *)*(u32 *)((u8 *)temp_v0_3 + 0xD8) + 0x40))(temp_v0_3);
        var_v0 = var_s6;
    }
    return var_v0;
}
