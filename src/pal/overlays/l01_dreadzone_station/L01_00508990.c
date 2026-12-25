/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern s32 func_L01_00508FD8(void *);
extern s32 func_L01_00508F20(void *);
extern void func_L01_00508EB0(void *);
extern void func_L01_005090A0(void *);
extern s32 func_L01_005B2560(void *p);
extern void func_00477AD0(void *, s32);
extern s32 func_L01_00598028(void *, f32, f32, f32);
extern void func_L00_0065B788(f32);
extern void func_0046C6B0(void *);
extern void func_00474368(void *object, s32 new_state, s32 param);
extern void func_00474148(void *, s32, s32, f32);
extern void func_L00_00621708(void *, s32, s32);
extern void func_L01_005A5EB0(void *);
extern void func_L00_005F3FC8(void *);
extern void func_00449A28(void *, void (*)(void *), void *);
extern void func_L01_00509180(void *);
extern u8 *func_0046C1F0(s32, s32);
extern void func_0047C2F0(void *, void *);
extern void func_00470FD0(void *);
extern s32 D_0021E8A4;
extern s32 D_0021E8A8;
extern u8 *D_003660F8[];
extern s32 D_00222B9C;
f32 D_002227B0 = 3.5f;
extern s32 *D_0021DE2C;

typedef struct {
    u8 pad0[0x144];
    u8 *x144;
    s32 x148;
    u8 pad14C[0x470 - 0x14C];
} Slot;
extern Slot D_00230380[];

typedef struct {
    u8 pad0[0x280];
    f32 f280;
    s32 f284;
    u8 pad288[0x294 - 0x288];
    f32 f294;
    u8 pad298[0x458 - 0x298];
    u8 f458;
    u8 pad459[0x482 - 0x459];
    u8 f482;
    u8 pad483[0x520 - 0x483];
    void *f520;
    u8 pad524[0x52C - 0x524];
    s32 f52C;
    u8 pad530[0x548 - 0x530];
    s32 f548;
    u8 *f54C;
} Data;

/* Per-frame update of the object: draws down its timer, changes its animation at
 * two points of it, keeps its attached effect alive and fills the empty slots. */
s32 func_L01_00508990(u8 *object) {
    Data *d = *(Data **)(object + 0xAC);
    f32 f20;
    s32 a1;
    s32 i;

    if (func_L01_00508FD8(object)) {
        if (d->f458 != 0 && func_L01_00508F20(object) != 0) {
            func_L01_00508EB0(object);
        }
        return 0;
    }
    d->f294 = D_002227B0;
    func_L01_005090A0(object);
    a1 = 1;
    if (*(f32 *)(D_003660F8[0] + 0x2E20) <= 0.0f) {
        s32 b;
        if (D_0021E8A4 != 0) {
            a1 = 0;
        } else {
            b = D_0021E8A8;
            if (b == 1 && *(f32 *)(D_003660F8[1] + 0x2E20) <= 0.0f) a1 = 0;
            else if (D_0021E8A4 != 0 || b != 1) a1 = 0;
        }
    }
    if (d->f548 != 0) {
        *(s32 *)(object + 0x98) = 0;
    } else if (d->f280 > 0.0f) {
        *(s32 *)(object + 0x98) = *(s32 *)(*(u8 **)(object + 0x24) + 0x10);
    }
    if (a1) {
        func_L01_005B2560(object);
    }
    func_00477AD0(object, 0);
    func_L01_00598028(object, 32.0f, -1.0f, 0.0f);
    func_L00_0065B788(d->f280 / (f32)d->f284);
    f20 = d->f280 / (f32)d->f284;
    if (d->f52C == 0 && f20 <= 0.75f) {
        if (d->f520 != 0) {
            func_0046C6B0(d->f520);
            d->f520 = 0;
        }
        func_00474368(object, 4, -1);
        if (object[0x54] != 0x17) {
            func_00474148(object, 0x17, 8, 0.0f);
        }
        d->f52C = 1;
    }
    if (d->f52C == 1 && f20 <= 0.45f) {
        if (d->f520 != 0) {
            func_0046C6B0(d->f520);
            d->f520 = 0;
        }
        func_00474368(object, 4, -1);
        if (object[0x54] != 0x17) {
            func_00474148(object, 0x17, 8, 0.0f);
        }
        d->f52C = 2;
    }
    func_L00_00621708(object, 5, -1);
    func_L01_005A5EB0(object);
    func_L00_005F3FC8(object);
    if (d->f548 != 0) {
        func_00449A28(&D_00222B9C, func_L01_00509180, object);
        if (d->f548 != 0 && d->f54C == 0) {
            d->f54C = func_0046C1F0(0x2706, 0x80);
            if (d->f54C != 0) {
                func_0047C2F0(d->f54C, object);
                *(f32 *)(d->f54C + 0x70) = *(f32 *)(*(u8 **)(d->f54C + 0x24) + 0x24) * 1.75f;
            }
        }
    }
    if (d->f548 == 0 && d->f54C != 0) {
        func_0046C6B0(d->f54C);
        d->f54C = 0;
    }
    if (d->f54C != 0) {
        vu0_q delta = vu0_const_x(0x3FE00000);

        *(u16 *)(d->f54C + 0x34) |= 0x41;
        *(vu0_q *)(d->f54C + 0x10) = *(vu0_q *)(object + 0x10);
        *(vu0_q *)(d->f54C + 0x10) = vu0_add_z(*(vu0_q *)(d->f54C + 0x10), delta);
        func_00470FD0(d->f54C);
    }
    for (i = 0; i < *D_0021DE2C; i++) {
        Slot *e = &D_00230380[i];
        if (e->x144 == NULL) {
            e->x144 = object;
            e->x148 = 0;
        }
    }
    d->f482 = 0;
    return 0;
}
