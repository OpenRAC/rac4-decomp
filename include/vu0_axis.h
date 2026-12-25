#ifndef VU0_AXIS_H
#define VU0_AXIS_H

#include "vu0.h"

/* FAKEMATCH: the count of the axis branch goes to $vf21 by the compiler's own qmtc2: it stands in the delay slot of a jal
 * (func_L04_003FED50, 0x3FEED0) and of a bne (func_L01_004E7320), where an asm never goes, and work of later statements
 * stands in front of it. Only a variable of that register gives such a move; nothing reads it. */
register vu0_q vu0_vf21 __asm__("vf21");

/*
 * vu0_turn_axis(axis, angle, vf15): the quaternion of a turn about x, y or z (axis 0, 1 or 2): the program at 0xC60 with half the
 * angle in $vf15, a branch that adds the sine to the lane of the axis, the cosine into w. vf15 is an s32 of the caller.
 * FAKEMATCH: no instruction names the scratch spare_. It holds the register that the disc skips: the count is in $a2 and $v1
 * where $v0 is free (func_L02_004CA0E8).
 */
#define vu0_turn_axis(axis, angle, vf15)                                                                       \
    __extension__({                                                                                            \
        vu0_q turn_, word_, half_, spare_;                                                                     \
        s32 axis_ = (axis);                                                                                    \
        __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(turn_));                                                     \
        __asm__("mfc1 %0, %1" : "=r"(half_) : "f"((angle) * 0.5f));                                            \
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(half_) : "vf15");                                      \
        __asm__("vcallms 0xC60\n\t.set noreorder\n\tbeq %4, $0, 1f\n\taddi %2, %4, -1\n\t"                     \
                "beq %2, $0, 2f\n\tnop\n\tb 3f\n\tvaddx.z %0, %0, $vf15x\n"                                     \
                "2:\tb 3f\n\tvaddx.y %0, %0, $vf15x\n"                                                         \
                "1:\tvaddx.x %0, %0, $vf15x\n"                                                                 \
                "3:\n\t.set reorder\n\tvsuby.w %0, %0, $vf15y"                                                 \
                : "+j"(turn_), "=&r"(spare_), "=&r"(word_), "=h"(vf15) : "r"(axis_), "3"(vf15) : "vf15");      \
        vu0_vf21 = word_;                                                                                      \
        turn_;                                                                                                 \
    })

/* vu0_axis_quat_of(axis, angle): the same as an inline with a vf15 of its own. */
static __inline__ vu0_q vu0_axis_quat_of(s32 axis, f32 angle) {
    s32 vf15;

    return vu0_turn_axis(axis, angle, vf15);
}

/*
 * vu0_axis_quat_read(axis, angle), vu0_turn_axis_read(axis, angle, vf15): the same where the program only reads vf15 (the
 * state is an input of its asm, not an output): the qmtc2 of a second turn then depends on the first one's qmtc2 too, and
 * sched2 takes the first qmtc2 in front of the mul.s of the second angle (the tie goes to the insn with more dependents).
 * SN 2.95.3, func_L04_0049DE28 (2788 bytes, four turns): this form 0, vu0_axis_quat_of 2 words. The other way round
 * func_L01_004EF488 (6 words) and func_L04_0049F750 (4 words); eleven other functions are exact with both.
 */
#define vu0_turn_axis_read(axis, angle, vf15)                                                                  \
    __extension__({                                                                                            \
        vu0_q turn_, word_, half_, spare_;                                                                     \
        s32 axis_ = (axis);                                                                                    \
        __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(turn_));                                                     \
        __asm__("mfc1 %0, %1" : "=r"(half_) : "f"((angle) * 0.5f));                                            \
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(half_) : "vf15");                                      \
        __asm__("vcallms 0xC60\n\t.set noreorder\n\tbeq %4, $0, 1f\n\taddi %2, %4, -1\n\t"                     \
                "beq %2, $0, 2f\n\tnop\n\tb 3f\n\tvaddx.z %0, %0, $vf15x\n"                                     \
                "2:\tb 3f\n\tvaddx.y %0, %0, $vf15x\n"                                                         \
                "1:\tvaddx.x %0, %0, $vf15x\n"                                                                 \
                "3:\n\t.set reorder\n\tvsuby.w %0, %0, $vf15y"                                                 \
                : "+j"(turn_), "=&r"(spare_), "=&r"(word_) : "h"(vf15), "r"(axis_) : "vf15");                  \
        vu0_vf21 = word_;                                                                                      \
        turn_;                                                                                                 \
    })

static __inline__ vu0_q vu0_axis_quat_read(s32 axis, f32 angle) {
    s32 vf15;

    return vu0_turn_axis_read(axis, angle, vf15);
}

/*
 * The same program where the angle stays in $vf15 over a loop (func_L01_004FD808, 660 bytes): vu0_axis_angle(regs, state, angle,
 * spare) puts its word there, vu0_axis_held(turn, axis, regs, state, left) makes one quaternion in turn, a cleared vector, and
 * hands out the branch's count, vu0_load_word_apart(p, spare) reads the word of the angle through an FP register.
 * FAKEMATCH: regs is no memory of the original. It is the output of the first asm and an input of the second because $vf15 was a
 * register variable of the original and each of its writes stays behind the stores in front of it; as two more such variables
 * the loop is the same but the counter goes one place too early. The scratch outputs a and b, and spare, are named by no instruction:
 * they hold registers that the disc skips. volatile: the asm must not leave the loop, since nothing tells GCC that it reads $vf15.
 */
typedef struct {
    f32 vf15;
    f32 vf21;
} Vu0AxisRegs;

#define vu0_axis_angle(regs, state, angle, spare) \
    __asm__("qmtc2.ni %2, $vf15" : "=m"(regs), "=h"(state) : "r"(angle), "r"(spare) : "vf15")

static __inline__ vu0_q vu0_axis_held(vu0_q turn, s32 axis, Vu0AxisRegs *regs, s32 state, s32 *left) {
    s32 a, b;

    __asm__ __volatile__("vcallms 0xC60\n\t.set noreorder\n\tbeq %4, $0, 1f\n\taddi %3, %4, -1\n\t"
                         "beq %3, $0, 2f\n\tnop\n\tb 3f\n\tvaddx.z %0, %0, $vf15x\n"
                         "2:\tb 3f\n\tvaddx.y %0, %0, $vf15x\n"
                         "1:\tvaddx.x %0, %0, $vf15x\n"
                         "3:\t.set reorder"
                         : "+j"(turn), "=&r"(a), "=&r"(b), "=&r"(*left) : "r"(axis), "m"(*regs), "h"(state) : "vf15");
    __asm__("vsuby.w %0, %0, $vf15y" : "+j"(turn) : "h"(state));
    return turn;
}

#define vu0_axis_left(state, left) __asm__("qmtc2.ni %1, $vf21" : "=h"(state) : "r"(left) : "vf21")

static __inline__ s32 vu0_load_word_apart(const f32 *p, s32 *spare) {
    f32 x;
    s32 word;

    __asm__("lwc1 %0, %3\n\tmfc1 %1, %0" : "=&f"(x), "=r"(word), "=r"(*spare) : "m"(*p));
    return word;
}

/*
 * vu0_turn_axis_from(clear, axis, angle, vf15): vu0_turn_axis whose cleared vector is the caller's: the disc clears it far in
 * front of the turn and keeps it in the frame over the calls between (func_L05_00466D18, 0x466FBC and 0x4672B4).
 * FAKEMATCH: spare_ and vu0_vf21 as in vu0_turn_axis.
 * SN 2.95.3, func_L05_00466D18 (1544 bytes): this form 0, vu0_turn_axis 8 bytes short.
 */
#define vu0_turn_axis_from(clear, axis, angle, vf15)                                                           \
    __extension__({                                                                                            \
        vu0_q turn_;                                                                                           \
        vu0_q word_, spare_, half_;                                                                            \
        turn_ = (clear);                                                                                       \
        __asm__("mfc1 %0, %1" : "=r"(half_) : "f"((angle) * 0.5f));                                            \
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(half_) : "vf15");                                      \
        __asm__("vcallms 0xC60\n\t.set noreorder\n\tbeq %4, $0, 1f\n\taddi %2, %4, -1\n\t"                     \
                "beq %2, $0, 2f\n\tnop\n\tb 3f\n\tvaddx.z %0, %0, $vf15x\n"                                    \
                "2:\tb 3f\n\tvaddx.y %0, %0, $vf15x\n"                                                         \
                "1:\tvaddx.x %0, %0, $vf15x\n"                                                                 \
                "3:\n\t.set reorder\n\tvsuby.w %0, %0, $vf15y"                                                 \
                : "+j"(turn_), "=&r"(spare_), "=&r"(word_), "=h"(vf15) : "r"(axis), "3"(vf15) : "vf15");       \
        vu0_vf21 = word_;                                                                                      \
        turn_;                                                                                                 \
    })

/*
 * vu0_axis_quat_half(axis, half): vu0_axis_quat_of for a caller that has half
 * the angle already, read as it is from its field: no mul.s stands in front of
 * the mfc1.
 *
 * US listing: func_L01_004FB400, 0x4FB5CC (`mfc1 v0,f20; lqc2 vf1; qmtc2
 * v0,vf15`, in a loop, the cleared vector kept in the frame).
 *
 * FAKEMATCH: spare and vu0_vf21 as in vu0_turn_axis.
 *
 * SN 2.95.3, func_L01_004FB400 (752 bytes), differing bytes:
 *   this helper                                            0
 *   vu0_axis_quat_of                              size (772)
 *   vu0_axis_turn with vu0_word(half), vu0_axis_done      49
 */
static __inline__ vu0_q vu0_axis_quat_half(s32 axis, f32 half) {
    vu0_q turn, word, half_word, spare;
    s32 vf15;

    __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(turn));
    __asm__("mfc1 %0, %1" : "=r"(half_word) : "f"(half));
    __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(half_word) : "vf15");
    __asm__("vcallms 0xC60\n\t.set noreorder\n\tbeq %4, $0, 1f\n\taddi %2, %4, -1\n\t"
            "beq %2, $0, 2f\n\tnop\n\tb 3f\n\tvaddx.z %0, %0, $vf15x\n"
            "2:\tb 3f\n\tvaddx.y %0, %0, $vf15x\n"
            "1:\tvaddx.x %0, %0, $vf15x\n"
            "3:\n\t.set reorder\n\tvsuby.w %0, %0, $vf15y"
            : "+j"(turn), "=&r"(spare), "=&r"(word), "=h"(vf15) : "r"(axis), "3"(vf15) : "vf15");
    vu0_vf21 = word;
    return turn;
}

#endif /* VU0_AXIS_H */
