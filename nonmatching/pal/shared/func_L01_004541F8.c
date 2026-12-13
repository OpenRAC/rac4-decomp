/* cflags: -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 0/456 after relocation masking. Interface or input assumptions under review.
 * The caller uses a floating result from func_00548478. The existing implementation returns an integer.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_004541F8 nonmatching/pal/shared/func_L01_004541F8.c --diff
 */
#include "vu0.h"
#include "ee_masks.h"

extern f32 func_00548478(s32, s32, s32, s32);
extern void func_004742B0(u8 *, s32, s32, vu0_q, f32);
extern s32 func_0054BD48(s32, s32);
extern void *func_00548D28(s32, s32);
extern s32 func_0054BCF0(s32, s32, s32);
extern f32 D_L01_00220A40;

void func_L01_004541F8(u8 *arg0, vu0_q arg1, u8 *arg2) {
    u8 *ptr0;
    u8 *ptr1;
    u8 *ptr2;
    u8 *ptr3;
    u8 *ptr4;
    u8 *ptr5;
    f32 scalar6;
    s32 value7;
    u8 *ptr8;
    u8 *ptr9;
    s32 value10;
    u8 *ptr11;
    u8 *ptr12;
    s32 value13;
    u8 *ptr14;
    u8 *ptr15;
    s32 value16;
    u8 *ptr17;
    u8 *ptr18;
    s32 value19;
    u8 *ptr20;
    s32 value21;
    u8 value22;
    vu0_q vec23;
    f32 scalar24;

    ptr4 = *(u8 **)(arg0 + 0xAC);
    ptr5 = *(u8 **)(ptr4 + 0x1C);
    scalar6 = func_00548478(*(s32 *)(ptr5 + 0x26E4), 15, 0, (s32)(*(f32 *)(ptr5 + 0x2FB0)));
    func_004742B0(arg2, *(s32 *)(ptr5 + 0x2EF0), 0x801, arg1, scalar6);
    value7 = func_0054BD48(*(s32 *)(*(u8 **)(ptr4 + 0x1C) + 0x26E4), 15);
    if (value7 == 7) {
        *(s32 *)(arg2 + 0x14) = ee_set_flag(*(s32 *)(arg2 + 0x14), 7);
    }
    value10 = func_0054BD48(*(s32 *)(*(u8 **)(ptr4 + 0x1C) + 0x26E4), 15);
    if (value10 == 8) {
        *(s32 *)(arg2 + 0x14) = ee_set_flag(*(s32 *)(arg2 + 0x14), 6);
    }
    value13 = func_0054BD48(*(s32 *)(*(u8 **)(ptr4 + 0x1C) + 0x26E4), 15);
    if (value13 == 3) {
        *(s32 *)(arg2 + 0x14) = ee_set_flag(*(s32 *)(arg2 + 0x14), 23);
    }
    value16 = func_0054BD48(*(s32 *)(*(u8 **)(ptr4 + 0x1C) + 0x26E4), 15);
    if (value16 == 6) {
        *(s32 *)(arg2 + 0x14) = ee_set_flag(*(s32 *)(arg2 + 0x14), 8);
    }
    value19 = func_0054BD48(*(s32 *)(*(u8 **)(ptr4 + 0x1C) + 0x26E4), 15);
    if (value19 == 5) {
        *(s32 *)(arg2 + 0x14) = ee_set_flag(*(s32 *)(arg2 + 0x14), 10);
    }
    ptr20 = func_00548D28(15, 0);
    *(u8 *)(arg2 + 0x19) = *(u8 *)(ptr20 + 0x2F);
    value21 = func_0054BCF0(*(s32 *)(*(u8 **)(ptr4 + 0x1C) + 0x26E4), 15, 4);
    if (value21 > 0) {
        value22 = *(u8 *)(arg2 + 0x19);
        *(s32 *)(arg2 + 0x14) = (*(s32 *)(arg2 + 0x14) | 32);
        vec23 = *(vu0_q *)(arg2);
        scalar24 = D_L01_00220A40;
        *(u8 *)(arg2 + 0x19) = (value22 + value21);
        *(vu0_q *)(arg2) = vu0_scale_f(vec23, (((f32)(value21)*scalar24) + 1.0f));
    }
}
