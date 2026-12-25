#ifndef VU0_AXIS_HELD_H
#define VU0_AXIS_HELD_H

#include "vu0_axis.h"

/*
 * vu0_turn_axis_held(out, axis, state, count): one of several turns about x, y or z by the same angle: the program at 0xC60 with half the
 * angle in $vf15, which vu0_vf15 = vu0_held_angle(half); has put there, the sine added to the lane of the axis, the cosine into w. state
 * chains the turns; count is a variable of the caller. vu0_turn_axis_held_by(.., spare, count): the scratch that no instruction names is
 * the caller's too.
 * FAKEMATCH: vu0_vf15 is a variable of $vf15, and count goes to $vf21 by the compiler's own qmtc2 (vu0_axis.h): the word of the angle is
 * moved once in front of four turns, and stores stand between the turns and the moves of the counts (func_L02_004C9E30). The store to
 * out stands in front of the move, else combine makes $vf21 the output of the asm.
 * A header of its own: a file that declares $vf15 as a variable gives out its registers in another way (three users of vu0_axis.h change).
 */
register vu0_q vu0_vf15 __asm__("vf15");

/* The word of half the angle, for vu0_vf15 (a quadword: the caller keeps it over several turns). */
static __inline__ vu0_q vu0_held_angle(f32 half) {
    vu0_q word;

    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(half));
    return word;
}

#define vu0_turn_axis_held_by(out, axis, state, spare, count)                                                  \
    __extension__({                                                                                            \
        vu0_q turn_;                                                                                           \
        s32 axis_ = (axis);                                                                                    \
        __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(turn_));                                                     \
        __asm__("vcallms 0xC60\n\t.set noreorder\n\tbeq %4, $0, 1f\n\taddi %2, %4, -1\n\t"                     \
                "beq %2, $0, 2f\n\tnop\n\tb 3f\n\tvaddx.z %0, %0, $vf15x\n"                                    \
                "2:\tb 3f\n\tvaddx.y %0, %0, $vf15x\n"                                                         \
                "1:\tvaddx.x %0, %0, $vf15x\n"                                                                 \
                "3:\n\t.set reorder\n\tvsuby.w %0, %0, $vf15y"                                                 \
                : "+j"(turn_), "=&r"(spare), "=&r"(count), "=h"(state) : "r"(axis_), "j"(vu0_vf15));           \
        (out) = turn_;                                                                                         \
        vu0_vf21 = (count);                                                                                    \
    })

#define vu0_turn_axis_held(out, axis, state, count)                                                            \
    __extension__({                                                                                            \
        vu0_q spare_;                                                                                          \
        vu0_turn_axis_held_by(out, axis, state, spare_, count);                                                \
    })

/*
 * vu0_turn_axis_direct(axis, angle, vf15): vu0_turn_axis_read (vu0_axis.h) whose count of the branches goes straight into vu0_vf21: a move
 * of its own takes a register of its own, here the count and the axis share one (`li t5, 1; addi t5, t5, -1`).
 * Retail: func_L04_00498088, four sites.
 * It needs nothing of vu0_vf15: it stands here because few files include this header.
 */
#define vu0_turn_axis_direct(axis, angle, vf15)                                                                \
    __extension__({                                                                                            \
        vu0_q turn_, half_;                                                                                    \
        s32 spare_;                                                                                            \
        s32 axis_ = (axis);                                                                                    \
        __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(turn_));                                                     \
        __asm__("mfc1 %0, %1" : "=r"(half_) : "f"((angle) * 0.5f));                                            \
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(half_) : "vf15");                                      \
        __asm__("vcallms 0xC60\n\t.set noreorder\n\tbeq %4, $0, 1f\n\taddi %2, %4, -1\n\t"                     \
                "beq %2, $0, 2f\n\tnop\n\tb 3f\n\tvaddx.z %0, %0, $vf15x\n"                                    \
                "2:\tb 3f\n\tvaddx.y %0, %0, $vf15x\n"                                                         \
                "1:\tvaddx.x %0, %0, $vf15x\n"                                                                 \
                "3:\n\t.set reorder\n\tvsuby.w %0, %0, $vf15y"                                                 \
                : "+j"(turn_), "=&r"(spare_), "=r"(vu0_vf21) : "h"(vf15), "r"(axis_) : "vf15");                \
        turn_;                                                                                                 \
    })

#endif /* VU0_AXIS_HELD_H */
