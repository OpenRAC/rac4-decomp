/* cflags: @divpad */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));
extern s64 func_L01_004E3748(u8 *object);
extern s32 func_L01_004E3690(u8 *);
extern void func_L01_004E35D0(void *arg0);
extern void func_L01_004E3640(void *object);
extern void func_L01_004E38D0(void *);
extern s32 func_L01_00593D50(void *, f32, f32, f32);
extern s32 func_L01_005AE158(void *p);
extern void func_004771B0(void *, s32);
extern void func_L00_00658838(f32);
extern s32 func_004534D0(void *p);
extern s32 func_00472560(s32);
extern s32 func_0045D7B0(s16, s16, s16, s32, f32, f32, f32, f32);
extern void func_00473A88(u8 *object, u8 new_state, s32 param);
extern void func_00473868(void *, s32, s32, f32);
extern void func_L00_0061E6E0(void *, s32, s32);
extern void func_L00_005F15B8(s32 arg0);
extern void func_004742D8(void *, u128, s32, f32, f32, f32, s32, s32, s32);
extern s32 D_0021E824;
extern s32 D_0021E828;
extern u8 *D_003660F8[];
extern s32 *D_0021DDA4;

typedef struct {
    u8 pad0[0x144];
    u8 *x144;
    s32 x148;
    u8 pad14C[0x470 - 0x14C];
} Slot;
extern Slot D_00230280[];

/* Per-frame update of an object's linked state. */
void func_L01_004E2FD8(u8 *object) {
    u8 *s1 = *(u8 **)(object + 0xAC);
    f32 f20;
    s32 a1;
    s32 i;
    if (func_L01_004E3748(object)) {
        if (s1[0x458] != 0) {
            if (func_L01_004E3690(object) != 0) {
                func_L01_004E35D0(object);
            }
        }
        return;
    }
    f20 = 0.0f;
    func_L01_004E38D0(object);
    func_L01_00593D50(object, 32.0f, -1.0f, f20);
    a1 = 1;
    if (*(f32 *)(D_003660F8[0] + 0x2E20) <= f20) {
        s32 b;
        if (D_0021E824 != 0) {
            a1 = 0;
        } else {
            b = D_0021E828;
            if (b == 1 && *(f32 *)(D_003660F8[1] + 0x2E20) <= f20) a1 = 0;
            else if (D_0021E824 != 0 || b != 1) a1 = 0;
        }
    }
    if (a1) {
        func_L01_005AE158(object);
    }
    func_004771B0(object, 0);
    func_L00_00658838(*(f32 *)(s1 + 0x280) / (f32)*(s32 *)(s1 + 0x284));
    f20 = *(f32 *)(s1 + 0x280) / (f32)*(s32 *)(s1 + 0x284);
    if (f20 > 0.25f) {
        if (func_004534D0(s1 + 0x544)) {
            *(s32 *)(s1 + 0x544) = 0xA8C;
            switch (func_00472560(4)) {
            case 0:
                func_0045D7B0(0x2AE6, 0x43A, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            case 1:
                func_0045D7B0(0x2AE7, 0x43B, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            case 2:
                func_0045D7B0(0x2AE8, 0x43C, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            case 3:
                func_0045D7B0(0x2AEC, 0x440, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            }
        }
    }
    if (*(s32 *)(s1 + 0x54C) == 0) {
        if (f20 < 0.75f) {
            *(s32 *)(s1 + 0x54C) = 1;
            func_00473A88(object, 0xE, -1);
            if (object[0x54] != 0x23) {
                func_00473868(object, 0x23, 8, 0.0f);
            }
        }
    }
    if (*(s32 *)(s1 + 0x54C) == 1) {
        if (f20 < 0.3f) {
            *(s32 *)(s1 + 0x54C) = 2;
            func_00473A88(object, 0xE, -1);
            if (object[0x54] != 0x23) {
                func_00473868(object, 0x23, 8, 0.0f);
            }
        }
    }
    if (*(f32 *)(s1 + 0x280) <= 0.0f) {
        if (object[0x54] != 0x21) {
            func_00473868(object, 0x21, 10, 0.0f);
        }
        func_00473A88(object, 0x17, -1);
        return;
    }
    func_L00_0061E6E0(object, 5, -1);
    func_L01_004E3640(object);
    func_L00_005F15B8((s32)object);
    for (i = 0; i < *D_0021DDA4; i++) {
        Slot *e = &D_00230280[i];
        if (e->x144 == NULL) {
            e->x144 = object;
            e->x148 = 0;
        }
    }
    func_004742D8(object, *(u128 *)(object + 0x10), 0x400000, 3.0f, 1.0f, 1.0f, 0, 1, 0);
    s1[0x482] = 0;
}
