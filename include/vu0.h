#ifndef VU0_H
#define VU0_H

#include "common.h"

/*
 * Vector-library asm helpers.
 *
 * The only inline assembly allowed in matched C, besides VU0 code
 * (CONTRIBUTING.md, "Build fidelity"; docs/agents/levers.md, "Vector-library
 * asm helpers"). Each helper stands for an instruction that retail proves was
 * asm in the original: SN GCC 2.95.3 cannot emit it from C, or cannot emit it
 * the way retail places it. Each is defined once, here, with its evidence.
 * A file uses a helper at all of its sites or none. A new helper needs the
 * same evidence: counts from retail and a compiler test, written below.
 * Same rule as rac3-decomp's include/vu0.h.
 *
 * Counts are over the generated disassembly of the US image and the level
 * overlays (asm/, every catalogued function once).
 */

typedef int vu0_q __attribute__((mode(TI)));

/*
 * qzero(dst): the quadword zero store `sq $zero, dst`.
 * SN cc1 cannot emit it from C: a 128-bit zero store (`*(vu0_q *)p = 0`)
 * comes out as `por` + `sq` from a register (tested 2026-11-30). Retail has
 * `sq $zero` in 162 functions. Outside hand-written and VU0 functions it sits
 * in a branch delay slot only 3 times (func_0046D860, func_00512940,
 * func_L01_00430D08), so qzero does not fit those three. A non-volatile
 * "=m" asm schedules freely and stays out of delay slots, like retail's.
 * A macro, not an inline function, so each use keeps its own source line
 * (gcc's cross-jumping merges only equal insns), as in rac3.
 */
#define qzero(d) __asm__("sq $0, %0" : "=m"(*(vu0_q *)(d)))

/*
 * qzero_f4(dst): the same `sq $zero, dst`, with a four-float operand.
 * qzero's TImode operand lets GCC prove that the clear cannot overlap a
 * nearby word field, so the scheduler may move a later plain store ahead of
 * it. A struct of four floats is a BLKmode memory operand, which GCC treats
 * as possibly overlapping every access, so the clear keeps its source place
 * among the surrounding stores. Retail needs that order in func_L01_006ACC90
 * (`sq $zero, 0x290`, `sq $zero, 0x2A0`, then `sw $zero, 0x2F4`): with qzero
 * the `sw` is scheduled first in sched1 and sched2 (BYTES 8/400, tested
 * 2026-12-11), with qzero_f4 the function matches. qzero itself cannot be
 * retyped: 5 of the 11 files using it then compile differently
 * (L01_00530508, game/00421AD8, game/00452CB8 and their PAL copies).
 * Use qzero_f4 only where retail keeps the clear in that order.
 */
typedef struct { f32 x, y, z, w; } vu0_f4;
#define qzero_f4(d) __asm__("sq $0, %0" : "=m"(*(vu0_f4 *)(d)))

/*
 * vec_x(v), vec_y(v), vec_z(v): read the x, y, z float lanes of a 128-bit
 * vector (`vu0_q`). Retail uses `mtc1 v, f` for x, `prot3w t, v; mtc1 t, f`
 * for y (2140 sites in 693 functions, 7 in delay slots), and
 * `pextuw t, $zero, v; mtc1 t, f` for z (703 sites in 390 functions, 0 in
 * delay slots). SN cc1 cannot emit any of the three from plain 128-bit C
 * (tested on func_L00_00695380, 2026-12-06): `(s32)v` emits `por` + `dsll32` +
 * `dsra32` before `mtc1` (SIZE 124/88), `union { vu0_q q; f32 f; }` spills to
 * the stack via `sq` + `lwc1` (SIZE 96/88), and shift/mask forms give
 * SIZE 108/88 without `prot3w` or `pextuw`. Pairing `prot3w`/`pextuw` with
 * `mtc1` using an earlyclobber `s32` scratch keeps the 128-bit vector type
 * and matches retail across the vector functions.
 */
static __inline__ f32 vec_x(vu0_q v) {
    f32 r;
    __asm__("mtc1 %1, %0" : "=f"(r) : "r"(v));
    return r;
}

static __inline__ f32 vec_y(vu0_q v) {
    f32 r;
    s32 t;
    __asm__("prot3w %1, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t) : "r"(v));
    return r;
}

static __inline__ f32 vec_z(vu0_q v) {
    f32 r;
    s32 t;
    __asm__("pextuw %1, $0, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t) : "r"(v));
    return r;
}

static __inline__ void vec_unpack(f32 *dst, vu0_q v) {
    dst[0] = vec_x(v);
    dst[1] = vec_y(v);
    dst[2] = vec_z(v);
}

/*
 * Offset xyz by the direction times the scalar. The result retains position's w.
 * PAL func_L01_004347C8 and func_L01_00444FC0 use this three-instruction
 * sequence, with compiler-generated VU0 loads and stores between instructions.
 * The caller enables the SN compiler's VU0 register class for the j operands.
 */
static __inline__ void vu0_offset_xyz(vu0_q *result, const vu0_q *pos,
                                     const vu0_q *dir, u32 scale_bits) {
    vu0_q target;
    vu0_q step;
    vu0_q scale;
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(scale_bits));
    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(step) : "0"(*dir), "j"(scale));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(target) : "0"(*pos), "j"(step));
    *result = target;
}

/*
 * plzcw_asm(x): `plzcw rd, x`, the EE's count of leading sign bits minus one
 * for a word. The game uses it as `30 - plzcw(n)`, the log2 of a power of two
 * (texture widths and heights). SN cc1 cannot emit a bare plzcw for an int:
 * its only form is __builtin_plzcw on a 128-bit value, which adds `por`
 * copies and a sign extension (nonmatching/game/func_00461570.c). Retail
 * has 80 `plzcw` in 22 functions, never in a delay slot. rac3-decomp has the
 * same helper.
 */
static __inline__ s32 plzcw_asm(s32 x) {
    s32 r;
    __asm__("plzcw %0, %1" : "=r"(r) : "r"(x));
    return r;
}

/*
 * abs_asm(x): the game's integer abs, `blezl x, 1f; sub x, $zero, x; 1:`
 * (the trapping `sub`, that is `neg`), always in place. SN cc1 cannot emit
 * it: its abs is `bltzl` + `negu` (the abs() builtin, which retail also has,
 * 9 times), and it never emits the trapping `sub`. Retail has the pair 24
 * times in 14 functions, never in a delay slot. spimdisasm marks those
 * functions "Handwritten function" for the `sub` alone; they are still C
 * (rac3-decomp's Matching-Patterns, "Integer abs"). `.set noreorder` keeps
 * the assembler from padding the branch-likely with a nop.
 */
static __inline__ s32 abs_asm(s32 x) {
    __asm__(".set push\n\t.set noreorder\n\tblezl %0, 1f\n\tsub %0, $0, %0\n\t.set pop\n1:" : "+r"(x));
    return x;
}

#endif /* VU0_H */
