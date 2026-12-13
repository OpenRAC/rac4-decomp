/* cflags: -mvu0-use-vf0-vf4 */
/* PAL SCES_532.85 near miss. SIZE ours 456 / disc 460. BYTES 43/460 including the unmatched tail.
 * First differing words at +0x30, +0x38, +0x6C, +0x98.
 * The call to func_L01_0053C428 follows its declared parameter count. The object is one word short.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_00408B48 nonmatching/pal/shared/func_L01_00408B48.c --diff
 */
#include "vu0.h"

extern u8 D_L01_00230380[];
extern s32 func_L01_00640588(u8 *, u8 *, s32, f32);
extern void func_L01_0053C428(s32, s32, u32, vu0_q *, s32, s32, f32, f32, f32, f32, f32, f32, f32);

void func_L01_00408B48(s32 arg0, u8 *arg1, s32 arg2) {
    union {
        vu0_q q;
        f32 x;
    } slot0;
    s32 value1;
    s32 value2;
    s32 value3;
    u8 *ptr4;
    u8 *ptr5;
    s32 value6;
    s32 value7;
    s32 value8;
    u8 *ptr9;
    u8 *ptr10;
    s16 value11;
    u8 *ptr12;
    s32 value13;
    s32 value14;
    s32 value15;
    u8 *ptr16;
    u8 *ptr17;
    s16 value18;
    u8 *ptr19;
    s32 value20;
    s32 value21;
    s32 value22;
    u8 *ptr23;
    u8 *ptr24;
    s16 value25;
    u8 *ptr26;
    vu0_q vec27;
    vu0_q vec28;
    vu0_q vec29;
    vu0_q vec30;
    f32 scalar31;
    s32 value32;
    u8 *ptr33;
    u8 *ptr34;
    s32 value35;
    u8 *ptr36;
    s32 value37;
    s32 value38;

    value2 = *(s32 *)(arg1 + 0x25CC);
    if (value2 == 29) {
        goto block14;
    }
    value3 = *(s32 *)(arg1 + 0x1AE0);
    if (value3 == 0) {
        *(s32 *)(arg1 + 0x1B0C) = 0;
        goto block107;
    }
block14:;
    if (arg2 == 0) {
        goto block106;
    }
    ptr4 = D_L01_00230380;
    ptr5 = *(u8 **)(arg1 + 0x14);
    value6 = *(s32 *)(ptr5 + 0x4C);
    value7 = ((s32(*)(u8 *))value6)(arg1);
    value8 = (value7 * 0x470);
    ptr9 = (value8 + ptr4);
    ptr10 = *(u8 **)(ptr9 + 0x50);
    value11 = *(s16 *)(ptr10 + 0x86);
    if (value11 == 23) {
        *(s32 *)(arg1 + 0x1B0C) = 0;
        goto block107;
    }
    ptr12 = *(u8 **)(arg1 + 0x14);
    value13 = *(s32 *)(ptr12 + 0x4C);
    value14 = ((s32(*)(u8 *))value13)(arg1);
    value15 = (value14 * 0x470);
    ptr16 = (value15 + ptr4);
    ptr17 = *(u8 **)(ptr16 + 0x50);
    value18 = *(s16 *)(ptr17 + 0x86);
    if (value18 == 19) {
        *(s32 *)(arg1 + 0x1B0C) = 0;
        goto block107;
    }
    ptr19 = *(u8 **)(arg1 + 0x14);
    value20 = *(s32 *)(ptr19 + 0x4C);
    value21 = ((s32(*)(u8 *))value20)(arg1);
    value22 = (value21 * 0x470);
    ptr23 = (value22 + ptr4);
    ptr24 = *(u8 **)(ptr23 + 0x50);
    value25 = *(s16 *)(ptr24 + 0x86);
    if (value25 == 20) {
        *(s32 *)(arg1 + 0x1B0C) = 0;
        goto block107;
    }
    ptr26 = *(u8 **)(arg1 + 0x1848);
    if (ptr26 == 0) {
        value1 = 0;
        goto block72;
    }
    vec27 = *(vu0_q *)(ptr26 + 0x10);
    vec28 = *(vu0_q *)(arg1 + 0xA0);
    vec29 = *(vu0_q *)(arg1 + 0x20);
    vec30 = vu0_sub_xyz(vec27, vec28);
    slot0.q = vu0_dot_xyz(vec30, vec29);
    scalar31 = vec_x(slot0.q);
    value32 = (0.0f <= scalar31);
    if (value32 != 0) {
        value1 = 1;
        goto block72;
    }
    value1 = 0;
block72:;
    ptr33 = (arg1 + 0x1B0C);
    ptr34 = (arg1 + 0x1B08);
    value35 = func_L01_00640588(ptr34, ptr33, value1, 150.0f);
    ptr36 = *(u8 **)(arg1 + 0x14);
    value37 = *(s32 *)(ptr36 + 0x4C);
    value38 = ((s32(*)(u8 *))value37)(arg1);
    func_L01_0053C428(value38, arg0, value35, NULL, 4, -1, 1.0f, 1.57079637f, 90.0f, 0.5f, 0.5f, 30.0f,
                      50.0f);
    goto block109;
block106:;
    *(s32 *)(arg1 + 0x1B0C) = 0;
block107:;
    *(s32 *)(arg1 + 0x1B08) = 0;
block109:;
}
