/*
 * SIZE ours 400 / disc 380. Vector normalization crosses scalar branches; the draft transfers VU values through GPRs between phases.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_00459A60 nonmatching/shared/func_L01_00459A60.c --diff
 */
#include "vu0.h"

extern void *D_00297680[];
extern s32 func_L01_0045C078(void *);
extern s32 func_L01_0045C0A0(void *);
extern s32 func_L01_0045C038(void *);
extern s32 func_L01_0045BFB0(void *);
extern s32 func_0048EB48(s32);
extern void func_L01_005D4C40(vu0_q *, vu0_q *, vu0_q *, void *, s32, f32);
extern void func_00473A88(void *, u8, s32);

/* Select a state from the active flags and distance to the computed target. */
void func_L01_00459A60(u8 *object)
{
    u8 *state = *(u8 **)(object + 0xAC);
    s32 flags;
    void *path;
    vu0_q target;
    vu0_q delta;
    vu0_q horizontal;
    vu0_q scratch;
    f32 radius;
    union {
        f32 scalar;
        u32 bits;
    } radius_bits;
    union {
        vu0_q vector;
        u32 lanes[4];
    } distance;

    if (object[0x69] == 6 || func_L01_0045C078(object) ||
        func_L01_0045C0A0(object) || state[0x614] || func_L01_0045C038(object))
        return;

    flags = *(s32 *)(state + 0x3D0);
    if (flags & 4) {
        if (func_L01_0045BFB0(object))
            func_00473A88(object, 11, 6);
        return;
    }
    if (!(flags & 1))
        return;

    path = D_00297680[func_0048EB48(*(u16 *)(state + 0x3DC))];
    *(void **)(state + 0x5F8) = path;
    func_L01_005D4C40(&target, (vu0_q *)(object + 0x10), (vu0_q *)(state + 0x3A0),
                      path, 0, 0.0f);
    __asm__(
        "lqc2 $vf3, %3\n\t"
        "lqc2 $vf2, %4\n\t"
        "vsub.xyz $vf3, $vf3, $vf2\n\t"
        "vmul.xyzw $vf1, $vf3, $vf3\n\t"
        "vaddy.x $vf4, $vf1, $vf1y\n\t"
        "sqc2 $vf4, %2\n\t"
        "qmfc2 %0, $vf3\n\t"
        "qmfc2 %1, $vf4"
        : "=r"(delta), "=r"(distance.vector), "=m"(scratch)
        : "m"(*(vu0_q *)(object + 0x10)), "m"(target)
        : "vf1", "vf2", "vf3", "vf4");

    radius = *(f32 *)(state + 0x3E4);
    if (vec_x(distance.vector) < radius * radius) {
        func_00473A88(object, 14, 6);
        return;
    }

    radius_bits.scalar = radius;
    if (distance.lanes[0] != 0) {
        __asm__(
            "qmtc2 %1, $vf2\n\t"
            "qmtc2 %2, $vf1\n\t"
            "qmtc2 %3, $vf4\n\t"
            "vrsqrt Q, $vf1x, $vf4x\n\t"
            "vwaitq\n\t"
            "vmulq.xy $vf2, $vf2, Q\n\t"
            "qmfc2 %0, $vf2"
            : "=r"(horizontal)
            : "r"(delta), "r"(radius_bits.bits), "r"(distance.vector)
            : "vf1", "vf2", "vf4");
    } else {
        __asm__(
            "qmtc2 %1, $vf2\n\t"
            "vsub.xy $vf2, $vf0, $vf0\n\t"
            "qmfc2 %0, $vf2"
            : "=r"(horizontal) : "r"(delta) : "vf2");
    }
    __asm__(
        "lqc2 $vf1, %1\n\t"
        "qmtc2 %2, $vf2\n\t"
        "vadd.xyz $vf1, $vf1, $vf2\n\t"
        "sqc2 $vf1, %0"
        : "=m"(*(vu0_q *)(state + 0x5A0))
        : "m"(target), "r"(horizontal) : "vf1", "vf2");
    func_00473A88(object, 13, 6);
}
