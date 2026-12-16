/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
/* PAL SCES_532.85 near miss. BYTES 125/1856 (59 words differ).
 * First differing words at +0x20C, +0x268, +0x274, +0x2F8.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L13_004DE138 nonmatching/pal/l13_maraxus_prison/func_L13_004DE138.c --diff
 */
#include "vu0.h"
typedef struct {
    s32 group, moving, start, end, pad, target, time, tick, events;
    f32 delay;
} State;
typedef struct {
    vu0_q v[8];
} Point;
typedef void (*Action)(u8 *);
extern s16 *D_L13_00288DA0[];
extern s32 D_L13_002229E0;
extern u8 *D_L13_00222994;
extern Point *D_L13_00222A20;
extern u8 D_L13_00222718;
extern void func_L13_004DE878(u8 *);
extern Action *func_0046DD08(s32, s32, s32);
extern void func_00474368(u8 *, s32, s32);
extern s32 func_004E2EF0(s32, s32, u8 *);
extern void func_004E29B8(u8 *, s32);
extern void func_L01_005A89C0(u8 *);
extern void func_L13_004DE970(u8 *);
extern void func_00449A28(u8 *, Action, u8 *);

void func_L13_004DE138(u8 *a) {
    State *d = *(State **)(a + 172);
    s32 all, first, ready, duration;
    u8 *o;
    s16 *p;
    vu0_q start, delta, pos;
    f32 f;
    switch (a[32]) {
    case 0:
        func_L13_004DE878(a);
        return;
    case 1:
        if ((a[190] ^ 1) & 1) {
            first = 1;
            a[190] |= 1;
        } else
            first = 0;
        if (first) {
            {
                s32 id;
                s16 *p1;
                for (p1 = D_L13_00288DA0[d->events]; (u8)(id = d->events) != 255 && id <= D_L13_002229E0 &&
                                                     p1 && (p1[-1] >= 0 || p1 == D_L13_00288DA0[id]);
                     ++p1) {
                    o = D_L13_00222994 + (*p1 & 0x7fff) * 256;
                    if (!o)
                        break;
                    func_0046DD08(*(s16 *)(o + 188), 12, 40)[1](o);
                }
            }
        }
        all = 1;
        {
            s32 id;
            s16 *p2;
            for (p2 = D_L13_00288DA0[d->group]; (u8)(id = d->group) != 255 && id <= D_L13_002229E0 && p2 &&
                                                (p2[-1] >= 0 || p2 == D_L13_00288DA0[id]);
                 ++p2) {
                o = D_L13_00222994 + (*p2 & 0x7fff) * 256;
                if (!o)
                    break;
                if (!(o[190] & 4)) {
                    all = 0;
                    break;
                }
            }
        }
        if (all)
            func_00474368(a, 2, -1);
        if (*(s16 *)(a + 110) == -1)
            *(s16 *)(a + 110) = func_004E2EF0(1, 4, a);
        break;
    case 2:
        if (*(s16 *)(a + 110) == -1)
            *(s16 *)(a + 110) = func_004E2EF0(1, 4, a);
        duration = (5 * d->time + 2) / 6;
        d->tick++;
        ready = 1;
        {
            s32 id;
            s16 *p3;
            for (p3 = D_L13_00288DA0[d->group]; (u8)(id = d->group) != 255 && id <= D_L13_002229E0 && p3 &&
                                                (p3[-1] >= 0 || p3 == D_L13_00288DA0[id]);
                 ++p3) {
                o = D_L13_00222994 + (*p3 & 0x7fff) * 256;
                if (!o)
                    break;
                if (!(o[190] & 4)) {
                    ready = 0;
                    break;
                }
            }
        }
        f = (f32)d->tick;
        f /= (f32)duration;
        delta = D_L13_00222A20[d->end].v[3];
        start = D_L13_00222A20[d->start].v[3];
        delta = vu0_sub_xyz(delta, start);
        pos = vu0_copy(vu0_add_xyz(start, vu0_scale_xyz(delta, vu0_from_float(f))));
        {
            s32 id;
            s16 *p4;
            for (p4 = D_L13_00288DA0[d->moving]; (u8)(id = d->moving) != 255 && id <= D_L13_002229E0 && p4 &&
                                                 (p4[-1] >= 0 || p4 == D_L13_00288DA0[id]);
                 ++p4) {
                o = D_L13_00222994 + (*p4 & 0x7fff) * 256;
                if (!o)
                    break;
                *(vu0_q *)(o + 16) = pos;
            }
        }
        if (d->tick >= duration) {
            {
                s32 id;
                s16 *p5;
                for (p5 = D_L13_00288DA0[d->moving]; (u8)(id = d->moving) != 255 && id <= D_L13_002229E0 &&
                                                     p5 && (p5[-1] >= 0 || p5 == D_L13_00288DA0[id]);
                     ++p5) {
                    o = D_L13_00222994 + (*p5 & 0x7fff) * 256;
                    if (!o)
                        break;
                    o[190] |= 4;
                }
            }
            D_L13_00222994[d->target * 256 + 190] |= 4;
            {
                s32 id;
                s16 *p6;
                for (p6 = D_L13_00288DA0[d->events]; (u8)(id = d->events) != 255 && id <= D_L13_002229E0 &&
                                                     p6 && (p6[-1] >= 0 || p6 == D_L13_00288DA0[id]);
                     ++p6) {
                    o = D_L13_00222994 + (*p6 & 0x7fff) * 256;
                    if (!o)
                        break;
                    func_0046DD08(*(s16 *)(o + 188), 12, 40)[2](o);
                }
            }
            func_004E29B8(a, 1);
            func_004E2EF0(2, 0, a);
            func_00474368(a, 3, -1);
        } else if (!ready)
            func_00474368(a, 1, -1);
        break;
    case 3:
        if ((a[190] ^ 1) & 1) {
            first = 1;
            a[190] |= 1;
        } else
            first = 0;
        if (first) {
            {
                s32 id;
                s16 *p7;
                for (p7 = D_L13_00288DA0[d->group]; (u8)(id = d->group) != 255 && id <= D_L13_002229E0 &&
                                                    p7 && (p7[-1] >= 0 || p7 == D_L13_00288DA0[id]);
                     ++p7) {
                    o = D_L13_00222994 + (*p7 & 0x7fff) * 256;
                    if (!o)
                        break;
                    func_L01_005A89C0(o);
                }
            }
        }
        d->delay -= 1.00000012f;
        if (d->delay < 0.0f) {
            d->delay = 0.0f;
            func_00474368(a, 4, -1);
        }
        break;
    case 4:
        *(s32 *)(a + 152) = 0;
        *(u16 *)(a + 52) |= 2;
    }
    func_00449A28(&D_L13_00222718, func_L13_004DE970, a);
}
