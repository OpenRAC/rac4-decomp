/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern u32 func_01EED8A4(s32, s32, s32);
extern s32 func_01EEE2DC(void);
extern s32 func_01EEE39C(void);
extern void *func_01EF33D4(s8 *arg0, u8 *arg1);
extern s32 func_01EF3DF4(void *arg0);
extern s32 func_01EF3DFC(s32 arg0);
extern s32 func_01EF4504(void *, u8 *, void **, s32, s32);
extern void assert_fail(char *arg0, s32 arg1);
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

/* Moves the focus in the direction of the pressed button: to the neighbor named by the widget if
   it is usable, otherwise by screen position. Plays page events and returns non-zero if the
   focus moved. */
s32 func_01EF4188(void *widget, u8 *input, void **listener, s32 arg3, s32 page)
{
    s32 direction;
    s32 target_name;
    s32 moved;
    void *target;
    s32 var_v0;
    s32 temp_s0;
    u8 temp_v1;
    void *temp_v1_2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;

    moved = 0;
    if (func_01EED8A4((s32)input, 0x11, 0) != 0 || *input == 0x81) {
        direction = 0;
    } else if (func_01EED8A4((s32)input, 0x11, 1) != 0 || *input == 0x82) {
        direction = 1;
    } else if (*input == 0x88) {
        direction = 1;
    } else if (func_01EED8A4((s32)input, 0x11, 3) != 0 || *input == 0x84) {
        direction = 3;
    } else if ((var_v0 = func_01EED8A4((s32)input, 0x11, 2)) != 0 || *input == 0x83) {
        direction = 2;
    } else {
        return var_v0;
    }

block_17:
    target = NULL;
    temp_v1_2 = (void *)func_01EF3DFC((s32)widget);
    target_name = 0;
    switch (direction) {
    case 0:
        target_name = *(s32 *)((u8 *)temp_v1_2 + 0x0);
        break;
    case 1:
        target_name = *(s32 *)((u8 *)temp_v1_2 + 0x4);
        break;
    case 2:
        target_name = *(s32 *)((u8 *)temp_v1_2 + 0x8);
        break;
    case 3:
        target_name = *(s32 *)((u8 *)temp_v1_2 + 0xC);
        break;
    default:
        assert_fail((char *)D_0019C8A0, 0xB0);
        break;
    }
    if (target_name != 0) {
        target = func_01EF33D4((s8 *)target_name, (u8 *)page);
        if (target != NULL) {
            if (((Obj *)target)->vB0->f28(target) == 0
                || func_01EF3DF4(target) == 0) {
                func_01EF3DFC((s32)target);
            } else {
                moved = 1;
            }
        } else {
            assert_fail((char *)D_0019C8A0, 0xCE);
        }
    }
    if (moved != 0) {
        ((Obj *)widget)->vB0->f18(widget, 0);
        ((Obj *)target)->vB0->f18(target, 1);
        if (target != widget) {
            temp_v0 = (void *)func_01EEE39C();
            ((void (*)(void *, s32, void *))*(u32 *)((u8 *)*(u32 *)temp_v0 + 0xC))(temp_v0, 0, D_0019C8B0);
        } else {
            temp_v0_2 = (void *)func_01EEE39C();
            ((void (*)(void *, s32, void *))*(u32 *)((u8 *)*(u32 *)temp_v0_2 + 0xC))(temp_v0_2, 6, D_0019C8B0);
        }
        temp_s0 = ((Obj *)widget)->vB0->f38(widget);
        ((Itf *)listener)->v0->f78(
            listener, temp_s0,
            ((Obj *)target)->vB0->f38(target));
    } else {
        moved = func_01EF4504(widget, input, listener, arg3, page);
    }
    var_v0 = moved;
    if (moved != 0) {
        temp_v0_3 = (void *)func_01EEE2DC();
        ((void (*)(void *))*(u32 *)((u8 *)*(u32 *)((u8 *)temp_v0_3 + 0xD8) + 0x40))(temp_v0_3);
        var_v0 = moved;
    }
    return var_v0;
}
