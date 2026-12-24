/* cflags: @divpad */
/* PAL version of func_L01_004E2FD8: frame counts for 50 Hz. */
#include "common.h"
#include "vu0.h"

extern s64 func_L01_004E3748(u8 *object);
extern s32 func_L01_004E3690(u8 *);
extern void func_L01_004E35D0(void *arg0);
extern void func_L01_004E3640(void *object);
extern void func_L01_004E38D0(void *);
extern s32 func_L01_00598028(void *, f32, f32, f32);
extern s32 func_L01_005B2560(void *p);
extern void func_00477AD0(void *, s32);
extern void func_L00_0065B788(f32);
extern s32 func_00453CE8(void *p);
extern s32 func_00472E40(s32);
extern s32 func_0045DFC8(s16, s16, s16, s32, f32, f32, f32, f32);
extern void func_L01_00591BD8(u8 *object, u8 new_state, s32 param);
extern void func_00474148(void *, s32, s32, f32);
extern void func_L00_00621708(void *, s32, s32);
extern void func_L00_005F3FC8(s32 arg0);
extern void func_00474BB0(void *, vu0_q, s32, f32, f32, f32, s32, s32, s32);
extern s32 D_L01_0021E8A4;
extern s32 D_L01_0021E8A8;
extern u8 *D_L01_003660F8[];
extern s32 *D_0021DE2C;

typedef struct {
    u8 pad0[0x144];
    u8 *x144;
    s32 x148;
    u8 pad14C[0x470 - 0x14C];
} Slot;

extern Slot D_L01_00230380[];

/* Per-frame update of an object's linked state. */
void func_L01_004E4F78__pal(u8 *object) {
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
    func_L01_00598028(object, 32.0f, -1.0f, f20);
    a1 = 1;
    if (*(f32 *)(D_L01_003660F8[0] + 0x2E20) <= f20) {
        s32 b;
        if (D_L01_0021E8A4 != 0) {
            a1 = 0;
        } else {
            b = D_L01_0021E8A8;
            if (b == 1 && *(f32 *)(D_L01_003660F8[1] + 0x2E20) <= f20) a1 = 0;
            else if (D_L01_0021E8A4 != 0 || b != 1) a1 = 0;
        }
    }
    if (a1) {
        func_L01_005B2560(object);
    }
    func_00477AD0(object, 0);
    func_L00_0065B788(*(f32 *)(s1 + 0x280) / (f32)*(s32 *)(s1 + 0x284));
    f20 = *(f32 *)(s1 + 0x280) / (f32)*(s32 *)(s1 + 0x284);
    if (f20 > 0.25f) {
        if (func_00453CE8(s1 + 0x544)) {
            *(s32 *)(s1 + 0x544) = 0x8CA;
            switch (func_00472E40(4)) {
            case 0:
                func_0045DFC8(0x2AE6, 0x43A, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            case 1:
                func_0045DFC8(0x2AE7, 0x43B, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            case 2:
                func_0045DFC8(0x2AE8, 0x43C, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            case 3:
                func_0045DFC8(0x2AEC, 0x440, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            }
        }
    }
    if (*(s32 *)(s1 + 0x54C) == 0) {
        if (f20 < 0.75f) {
            *(s32 *)(s1 + 0x54C) = 1;
            func_L01_00591BD8(object, 0xE, -1);
            if (object[0x54] != 0x23) {
                func_00474148(object, 0x23, 7, 0.0f);
            }
        }
    }
    if (*(s32 *)(s1 + 0x54C) == 1) {
        if (f20 < 0.3f) {
            *(s32 *)(s1 + 0x54C) = 2;
            func_L01_00591BD8(object, 0xE, -1);
            if (object[0x54] != 0x23) {
                func_00474148(object, 0x23, 7, 0.0f);
            }
        }
    }
    if (*(f32 *)(s1 + 0x280) <= 0.0f) {
        if (object[0x54] != 0x21) {
            func_00474148(object, 0x21, 8, 0.0f);
        }
        func_L01_00591BD8(object, 0x17, -1);
        return;
    }
    func_L00_00621708(object, 5, -1);
    func_L01_004E3640(object);
    func_L00_005F3FC8((s32)object);
    for (i = 0; i < *D_0021DE2C; i++) {
        Slot *e = &D_L01_00230380[i];
        if (e->x144 == NULL) {
            e->x144 = object;
            e->x148 = 0;
        }
    }
    func_00474BB0(object, *(vu0_q *)(object + 0x10), 0x400000, 3.0f, 1.0f, 1.0f, 0, 1, 0);
    s1[0x482] = 0;
}
