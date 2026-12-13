/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 -fno-schedule-insns */
/* PAL SCES_532.85 near miss. BYTES 42/516 (16 words differ).
 * First differing words at +0xB8, +0xBC, +0xC0, +0xC4.
 * Review the remaining code generation differences.
 * Reproduce with python3 tools/check_func.py --version pal func_0042EF48 nonmatching/pal/game/func_0042EF48.c --diff
 */
#include "vu0.h"

extern u8 *D_003367B8[];
extern u8 *func_004546C8(s32);
extern void func_004E2A48(s32);
extern void func_00497AD0(int, int, int);
extern f32 func_004750F0(vu0_q, vu0_q, s32, u8 *, f32);
extern vu0_q D_00239870[];
extern void func_0051B7B8(u8 *);
extern u8 *func_00476F70(s32);
extern void func_00520F80(u8 *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern void func_0051AA80(u8 *, s32);
extern void func_0046C6B0(u8 *);

typedef int (*GetIndex)(u8 *);
typedef void (*Action)(u8 *, int, int, int, int);

void func_0042EF48(u8 *obj, int reset, int mode) {
    u8 *data = *(u8 **)(obj + 0xAC);
    u8 *p = D_003367B8[*(int *)(data + 0x2B4)];
    u8 *slot = func_004546C8(*(s16 *)(data + 0x2B8));
    vu0_q pos;
    if (slot && obj == *(u8 **)(slot + 0x1C) && slot[0x10]) {
        func_004E2A48(*(int *)(data + 0x2B8));
        *(int *)(data + 0x2B8) = -1;
    }
    if (p) {
        if (p[0x266D])
            func_00497AD0((*(GetIndex *)(*(u8 **)(p + 0x14) + 0x4C))(p), 1, 1);
        *(int *)(p + 0x2DF0) = 0;
        if (p[0x266D]) {
            pos = *(vu0_q *)(obj + 0x10);
            if (func_004750F0(vu0_add_z(pos, vu0_scalar(0x40000000)), vu0_sub_z(pos, vu0_scalar(0x3F000000)),
                              0x10000, obj, *(f32 *)(p + 0x204)) < 1.0f)
                *(vu0_q *)(obj + 0x10) = D_00239870[0];
            *(vu0_q *)(p + 0xA0) = *(vu0_q *)(obj + 0x10);
            *(vu0_q *)(p + 0xB0) = *(vu0_q *)(obj + 0xF0);
        }
        if (reset) {
            func_0051B7B8(p);
            *(f32 *)(p + 0x2E20) = *(f32 *)(p + 0x2F24);
            slot = func_00476F70(*(int *)(p + 0x2EF0));
            if (slot)
                slot[0x3C] = 1;
            if (p[0x266D])
                func_00520F80(p, (vu0_q *)(obj + 0x10), (vu0_q *)(obj + 0xF0), 0, 1, 1, 0, 1);
        } else {
            (*(Action *)(*(u8 **)(p + 0x14) + 0x3C))(p, 118, 0, 1, 0);
            func_0051AA80(p, 0);
            if (p[0x266D])
                p[0x2662] = 1;
            else
                p[0x2662] = 2;
            *(u16 *)(p + 0x408) = 0;
            *(f32 *)(p + 0x2FB0) = 1.0f;
            *(int *)(p + 0x2FB4) = 0;
            *(u16 *)(p + 0x40A) = 0;
        }
    }
    func_0046C6B0(obj);
}
