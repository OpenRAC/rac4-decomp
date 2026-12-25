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
 * overlays (asm/, every catalogued function once), except where marked PAL.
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
 * pextlw_asm(a, b) interleaves the low two words of each register.
 * From low to high the result is b0, a0, b1, a1. pcpyld_asm(hi, lo)
 * joins the low doublewords of two such results into one quadword.
 *
 * The US catalogue (main, frontbin and distinct level functions, excluding
 * remnants) has 4726 pextlw in 958 functions, none in a delay slot, and
 * 3571 pcpyld in 1304 functions, 36 in delay slots. Of these, 396 pextlw
 * and 858 pcpyld read $zero directly, as in func_L01_0052F128 and
 * func_L01_004E4550 respectively.
 *
 * SN GCC 2.95.3 (tested 2026-12-14) adds por copies for __builtin_pextlw
 * on two u64 arguments. Both __builtin_pextlw(0, x) and
 * __builtin_pcpyld(v, 0) build zero with por. The J constraint and %z
 * let either source be $zero directly. Use these outside delay slots.
 */
static __inline__ vu0_q pextlw_asm(u64 a, u64 b) {
    vu0_q r;
    __asm__("pextlw %0, %z1, %z2" : "=r"(r) : "rJ"(a), "rJ"(b));
    return r;
}

static __inline__ vu0_q pcpyld_asm(vu0_q hi, vu0_q lo) {
    vu0_q r;
    __asm__("pcpyld %0, %z1, %z2" : "=r"(r) : "rJ"(hi), "rJ"(lo));
    return r;
}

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
 * `mtc1` using an earlyclobber scratch keeps the 128-bit vector type
 * and matches retail across the vector functions.
 * In vec_y and vec_z the scratch is a quadword, because the first
 * instruction writes 128 bits. GCC weighs a variable by its size when it
 * gives out registers: with an s32 func_L00_00747638 has 7 words wrong. All
 * other users have the same bytes with either.
 */
static __inline__ f32 vec_x(vu0_q v) {
    f32 r;
    __asm__("mtc1 %1, %0" : "=f"(r) : "r"(v));
    return r;
}

static __inline__ f32 vec_y(vu0_q v) {
    f32 r;
    vu0_q t;
    __asm__("prot3w %1, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t) : "r"(v));
    return r;
}

static __inline__ f32 vec_z(vu0_q v) {
    f32 r;
    vu0_q t;
    __asm__("pextuw %1, $0, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t) : "r"(v));
    return r;
}

/*
 * Read W from a packed vector. On SCES_532.85, 149 adjacent
 * pcpyud/prot3w/mtc1 sequences in 101 distinct functions duplicate
 * the high doubleword, then rotate its second word into the low lane.
 * Every site uses two separate scratch GPRs distinct from the source.
 * None is in a branch delay slot. Use only for that sequence.
 *
 * SN GCC 2.95.3 -O2 on func_L01_00442018 spills union lane[3] via
 * sq/lwc1 and rejects wide shifts. __builtin_pcpyud with
 * __builtin_prot3w reuses a temporary and separates the operations.
 * With vec_y instead, the sequence is adjacent but the two scratch
 * registers are reversed and eight instruction words differ.
 *
 * bits is a quadword as in vec_y and vec_z: with s32 func_0042A6F0 has 6
 * words with $v0 and $v1 exchanged; the ten other users are exact both ways.
 */
static __inline__ f32 vec_w(vu0_q v) {
    vu0_q upper;
    vu0_q bits;
    f32 w;

    __asm__("pcpyud %1, %3, %3\n\t"
            "prot3w %2, %1\n\t"
            "mtc1 %2, %0"
            : "=f"(w), "=&r"(upper), "=&r"(bits) : "r"(v));
    return w;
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
 * Transfer a live VF lane straight to COP1. Unlike vec_x (a GPR input),
 * the intermediate is scratch for a single VU-to-FPU transfer. There are
 * 1914 adjacent qmfc2/mtc1 pairs sharing the GPR on PAL 38a11e96.
 * With SN 2.95.3 -O2, vec_x reloads the value into a late scratch,
 * displacing the table cursor in both XY and XYZ minimum reductions
 * (6 differing bytes in each). Express the pair as a unit so the
 * allocator can see its lifetime. No register choice is specified.
 * bits is a quadword because qmfc2 moves 128 bits. The allocator ranks a
 * register by its size too: with s32 func_L00_005D4570 has 5 words with
 * other registers; the other 51 US users match with both (2026-12-24).
 */
static __inline__ f32 vu0_read_x(vu0_q v) {
    f32 x;
    vu0_q bits;
    __asm__("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits) : "j"(v));
    return x;
}

/*
 * Macro-mode arithmetic on three-component vectors. The first operand is
 * also the destination, preserving the lanes outside the write mask.
 * SN 2.95.3 -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 emits lwc1, add.s,
 * sub.s, mul.s and swc1 for the corresponding float field operations.
 * It does not vectorize them. The PAL catalogue at 97e47a65 has 3382
 * vadd.xyz, 5042 vsub.xyz, 2889 vmulx.xyz, 1102 vaddx.z, 163 vsubx.z
 * and 798 vmove.w instructions. Let GCC allocate and schedule the loads,
 * stores and register transfers. Only the x lane of a scalar is meaningful.
 */
static __inline__ vu0_q vu0_scalar(s64 bits) {
    vu0_q value;
    __asm__("qmtc2 %1, %0" : "=j"(value) : "r"(bits));
    return value;
}

/* Materialize all four zero lanes. Passing 0 to vu0_scalar makes SN
 * 2.95.3 materialize a separate integer register for the same transfer.
 * The PAL catalogue has 399 qmtc2 from $zero in 82 functions.
 * a does nothing: no instruction names it. GCC moves an asm with one output
 * out of a loop; with a second output it stays, as in retail, which makes
 * the zero again on each pass. US listings (each function name once): 77
 * sites in 64 functions, 5 of them in a loop, in 4 functions.
 * SN 2.95.3, tested 2026-12-24, differing words in func_L00_0068E1C0 and
 * func_L01_003CD640: a in LO or HI 0 and 0, a in "r" 6 and 18, without a
 * size and size. func_00513A78 (no loop) matches with all but "r". */
static __inline__ vu0_q vu0_zero(void) {
    vu0_q v;
    s32 a;
    __asm__("qmtc2 $0, %0" : "=j"(v), "=l"(a));
    return v;
}

/* Import all lanes of a quadword parameter, as distinguished from a
 * scalar's low word. In expressions with both kinds of transfer SN
 * normally defers the argument transfer until the vector instruction. */
static __inline__ vu0_q vu0_from_quad(vu0_q raw) {
    vu0_q v;
    __asm__("qmtc2 %1, %0" : "=j"(v) : "r"(raw));
    return v;
}

/*
 * Horizontal sum using the VU accumulator. On the PAL image there are
 * 1793 vmaxw.xyzw, 4033 vmul.xyzw, 3547 vadday.x and 3540 vmaddz.x.
 * The scalar C dot product on SN 2.95.3 -O2 uses COP1 mul.s/add.s.
 * Keep the two dependent ACC operations together. The VU writes only x
 * of the result, preserving the other lanes of the all-ones vector.
 */
static __inline__ vu0_q vu0_ones(void) {
    vu0_q v;
    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(v));
    return v;
}

static __inline__ vu0_q vu0_scale(vu0_q a, vu0_q b) {
    vu0_q result;
    __asm__("vmulx.xyzw %0, %1, %2x" : "=j"(result) : "j"(a), "j"(b));
    return result;
}

static __inline__ vu0_q vu0_sub_y_w(vu0_q v, vu0_q a, vu0_q b) {
    __asm__("vsuby.w %0, %1, %2y" : "+j"(v) : "j"(a), "j"(b));
    return v;
}

static __inline__ vu0_q vu0_clear(void) {
    vu0_q result;
    __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(result));
    return result;
}

/* Preserve the original w at the 1891 PAL vsub.xyz clears. Plain C
 * writes individual components with scalar stores on SN 2.95.3 -O2. */
static __inline__ vu0_q vu0_clear_xyz(vu0_q v) {
    __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(v));
    return v;
}

/* Quaternion vector rotation with the stored quaternion already scaled.
 * The two cross products add a multiple of the original vector before
 * subtracting the reversed outer product. Only xyz of t is ever read.
 * 614 vmaddaw.xyz sites across PAL 38a11e96.
 */
static __inline__ vu0_q vu0_rotate_quat(vu0_q v, vu0_q q) {
    vu0_q t;
    __asm__("vopmula.xyz ACC, %2, %0\n\tvmaddaw.xyz ACC, %0, %2w\n\tvopmsub.xyz %1, %0, %2\n\tvopmula.xyz ACC, %2, %1\n\tvmaddaw.xyz ACC, %0, $vf0w\n\tvopmsub.xyz %0, %1, %2"
            : "+j"(v), "=&j"(t) : "j"(q));
    return v;
}

static __inline__ vu0_q vu0_mul(vu0_q a, vu0_q b) {
    vu0_q product;
    __asm__("vmul.xyzw %0, %1, %2" : "=j"(product) : "j"(a), "j"(b));
    return product;
}

/* A single vector operand also avoids the two separate GPR transfers
 * SN emits for vu0_mul(v, v) when v comes directly from a function. */
static __inline__ vu0_q vu0_square(vu0_q v) {
    vu0_q product;
    __asm__("vmul.xyzw %0, %1, %1" : "=j"(product) : "j"(v));
    return product;
}

/* Return x + y + weight.x * z in the x lane of the weight vector. */
static __inline__ vu0_q vu0_sum_xyz(vu0_q v, vu0_q weight) {
    __asm__("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %0, %1z" : "+j"(weight) : "j"(v));
    return weight;
}

static __inline__ vu0_q vu0_dot_xyz(vu0_q a, vu0_q b) {
    vu0_q product = vu0_mul(a, b);
    return vu0_sum_xyz(product, vu0_ones());
}

/*
 * The PAL disassembly has 642 vaddy.x, 1070 vsqrt, 3210 vwaitq and
 * 1093 vaddq.x sites. SN 2.95.3 -O2 emits scalar add.s and sqrt.s with
 * a library fallback for __builtin_sqrtf. The macro-mode version hands
 * the caller both the squared value (stored during Q latency) and the
 * square root in x. Keep the producer and consumer of Q in one block.
 */
static __inline__ vu0_q vu0_sum_xy(vu0_q v) {
    vu0_q sum;
    __asm__("vaddy.x %0, %1, %1y" : "=j"(sum) : "j"(v));
    return sum;
}

static __inline__ vu0_q vu0_sqrt_x(vu0_q *saved, vu0_q v) {
    vu0_q root;
    __asm__("vsqrt Q, %2x\n\tsqc2 %2, %1\n\tvwaitq\n\tvaddq.x %0, $vf0, Q" : "=j"(root), "=m"(*saved) : "j"(v));
    return root;
}

/*
 * Preserve the squared vector's YZW lanes while replacing X with length.
 * In 4497 PAL functions (resident 0043..0048 and nonzero level entries
 * in 003..004), 151 of 484 VSQRT X / stack save / wait / VADDQ X sites
 * write a separate register. At 86 sites in 68 functions it is the
 * product from VMUL, VADDAy, VMADDz followed by the two divide pads.
 * SN 2.95.3 -O2 @divpad -mvu0-use-vf0-vf3 uses COP1 for scalar sqrt
 * and vu0_sqrt_x reuses the sum in L01_0042C3A0 and L41_00446920.
 */
static __inline__ vu0_q vu0_length_x(vu0_q *saved, vu0_q sum, vu0_q squared) {
    __asm__("vsqrt Q, %2x\n\tsqc2 %2, %1\n\tvwaitq\n\tvaddq.x %0, $vf0, Q"
            : "+j"(squared), "=m"(*saved) : "j"(sum));
    return squared;
}

/*
 * Column-major transforms on PAL. We counted 1296 vmulax.xyzw,
 * 1299 vmadday.xyzw, 1025 vmaddaz.xyzw and 1034 vmaddw.xyzw.
 * SN GCC 2.95.3 -O2 uses scalar COP1 for a C matrix product. A fully
 * resident four-column asm needs five inputs at once. The common PAL
 * form uses only three VF registers, reloading columns as they expire.
 * Describe those loads with memory operands and keep the whole ACC
 * chain in one block. The point form implicitly adds a translation.
 */
static __inline__ vu0_q vu0_transform_point(vu0_q v, vu0_q x, vu0_q y,
                                            const vu0_q *z, const vu0_q *translation) {
    __asm__("vmulax.xyzw ACC, %0, %2x\n\tlqc2 %0, %3\n\tvmadday.xyzw ACC, %1, %2y\n\tvmaddaz.xyzw ACC, %0, %2z\n\tlqc2 %1, %4\n\tvmaddw.xyzw %0, %1, $vf0w"
            : "+&j"(x), "+&j"(y) : "j"(v), "m"(*z), "m"(*translation));
    return x;
}

static __inline__ vu0_q vu0_transform(vu0_q v, vu0_q x, vu0_q y,
                                      const vu0_q *z, const vu0_q *w) {
    __asm__("vmulax.xyzw ACC, %0, %2x\n\tlqc2 %0, %3\n\tvmadday.xyzw ACC, %1, %2y\n\tlqc2 %1, %4\n\tvmaddaz.xyzw ACC, %0, %2z\n\tvmaddw.xyzw %0, %1, %2w"
            : "+&j"(x), "+&j"(y) : "j"(v), "m"(*z), "m"(*w));
    return x;
}

/* A resident column can be reused or loaded before a potentially aliasing
 * store. Keep that read at its C definition. The PAL image has 14 adjacent
 * full-width rotation chains and 17 adjacent four-column transforms. * Four asms with ACC in LO, as vu0_turn, but all rows are loaded first: as
 * one asm func_L41_00443CD8 has 55 bytes wrong (SN 2.95.3, 2026-12-24).
 */
static __inline__ vu0_q vu0_rotate_resident(vu0_q v, vu0_q x, vu0_q y, vu0_q z) {
    vu0_q r;
    s32 acc;
    __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v));
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v));
    __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v));
    __asm__("vmaddw.xyzw %0, $vf0, %2w" : "=&j"(r) : "l"(acc), "j"(v));
    return r;
}

/*
 * VF0 is the architectural (0, 0, 0, 1) constant. The PAL image has
 * 32 transfers from VF0 to a GPR and 199 moves of VF0.w. Plain C
 * construction on SN 2.95.3 -O2 uses integer immediates or memory.
 */
static __inline__ vu0_q vu0_axis_w(void) {
    vu0_q v;
    __asm__("qmfc2 %0, $vf0" : "=r"(v));
    return v;
}

/*
 * Masked copies and arithmetic. Across the verified PAL catalogue there
 * are 347 vmove.xyz and 49 vmove.xy sites, 187 vmr32.xyzw, 241/219
 * vaddx.x/y and 21/22 vmulx.x/y. We also counted 1352 vopmula.xyz,
 * 1347 vopmsub.xyz and 74 vaddax.xyz. A synthetic C test of the cross
 * product, blend, shuffle, masked copy and scale/add with SN 2.95.3 -O2
 * generated only COP1 loads/stores and scalar arithmetic (252 bytes).
 * A masked destination is an input too. Do not lose its other lanes.
 *
 * vu0_cross_xyz(old, a, b): a x b in xyz, w from old.
 * vu0_lerp_xyz(a, b, t): the point t.x of the way from a to b in xyz, w
 * from a.
 * Both are one asm per instruction. acc stands for ACC and sits in LO, as in
 * vu0_turn below: no instruction names it. The cross has a result of its own;
 * written over old, func_00428608 has 12 words wrong.
 * US listings (each function name once): vopmula / vopmsub are adjacent at 241
 * sites and apart at 598, in 298 functions. vaddax with vf0.x / vmsubax /
 * vmaddx: 3 sites adjacent, 83 apart, in 66 functions.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing words, "size" where the length differs, "-" not tested.
 * Cross: A func_L00_00590790. Lerp: B func_L01_003EBEB8, C func_0043B9C0,
 * D func_L01_00414C58:
 *                                       A       B     C     D
 *   these helpers                       0       0     0     0
 *   one asm                             6    size     9    13
 *   "+j"(a) on each step, no acc     size       6     0    17
 *   acc as s32 in "r"                   -       3     0     3
 *   acc as f32 in "f"                   -       8     0     0
 *   acc in HI                           -       0     0     0
 * Cross: func_L00_00590790, func_004861E8, func_L15_004D97B8.
 * Lerp: func_L01_003EBEB8, func_0043B9C0, func_L01_00414C58.
 */
static __inline__ vu0_q vu0_cross_xyz(vu0_q old, vu0_q a, vu0_q b) {
    vu0_q r;
    s32 acc;
    __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
    __asm__("vopmsub.xyz %0, %2, %3" : "=j"(r) : "l"(acc), "j"(b), "j"(a), "0"(old));
    return r;
}

static __inline__ vu0_q vu0_lerp_xyz(vu0_q a, vu0_q b, vu0_q t) {
    s32 acc;
    __asm__("vaddax.xyz ACC, %1, $vf0x" : "=l"(acc) : "j"(a));
    __asm__("vmsubax.xyz ACC, %2, %3x" : "=l"(acc) : "0"(acc), "j"(a), "j"(t));
    __asm__("vmaddx.xyz %0, %2, %3x" : "+j"(a) : "l"(acc), "j"(b), "j"(t));
    return a;
}

static __inline__ vu0_q vu0_rotate_lanes(vu0_q v) {
    vu0_q rotated;
    __asm__("vmr32.xyzw %0, %1" : "=j"(rotated) : "j"(v));
    return rotated;
}

static __inline__ vu0_q vu0_add_x(vu0_q dst, vu0_q v) {
    __asm__("vaddx.x %0, %0, %1x" : "+j"(dst) : "j"(v));
    return dst;
}

static __inline__ vu0_q vu0_add_y(vu0_q dst, vu0_q v) {
    __asm__("vaddx.y %0, %0, %1x" : "+j"(dst) : "j"(v));
    return dst;
}

/*
 * Unit lengths use the implicit one in VF0.w. PAL also has 81 vmulq.xy
 * sites and 128 vsub.xy instructions. Plain C uses COP1 here.
 * The VU Q register has no C representation. Start its operation after
 * saving the square, then wait for it on the nonzero path. The destination
 * of the zero path retains the unmasked lanes of its input.
 */
static __inline__ void vu0_start_unit(vu0_q squared, vu0_q *saved) {
    *saved = squared;
    __asm__("vrsqrt Q, $vf0w, %0x" : : "j"(squared));
}

static __inline__ s32 vu0_begin_normalize(vu0_q squared, vu0_q *saved) {
    s32 bits;
    __asm__("qmfc2 %0, %1" : "=r"(bits) : "j"(squared));
    vu0_start_unit(squared, saved);
    return bits;
}

static __inline__ vu0_q vu0_apply_unit_xyz(const vu0_q *v) {
    vu0_q r;
    __asm__("vwaitq\n\tlqc2 %0, 0(%1)\n\tvmulq.xyz %0, %0, Q" : "=j"(r) : "r"(v), "m"(*v));
    return r;
}

/*
 * Projection onto a direction. Among 690 previously attempted PAL
 * functions, 137 have full VF copies, 106 have a contiguous square
 * or product and xyz sum, and 18 save a vector next to the transfer
 * of its squared length before vrsqrt. In 0041AED8 two loads and the
 * point difference overlap that reduction. SN 2.95.3 -O2 cannot put
 * a load inside vu0_sum_xyz. Using a C assignment for the independent
 * weight copy leaves 4 and 9 bytes different in 0041AF70 and 0041AED8.
 * The copy remains live through the guard. The original weights the z term.
 */
static __inline__ vu0_q vu0_copy(vu0_q v) {
    vu0_q copy;
    __asm__("vmove.xyzw %0, %1" : "=j"(copy) : "j"(v));
    return copy;
}

static __inline__ vu0_q vu0_squared_offset_xyz(vu0_q v, vu0_q weight, const vu0_q *origin,
                                                const vu0_q *point, vu0_q *offset) {
    vu0_q a, product, b;
    __asm__("vmul.xyzw %2, %4, %4\n\tlqc2 %1, %5\n\tvadday.x ACC, %2, %2y\n\tlqc2 %3, %6\n\tvmaddz.x %0, %0, %2z\n\tvsub.xyz %3, %3, %1"
            : "+j"(weight), "=&j"(a), "=&j"(product), "=&j"(b) : "j"(v), "m"(*origin), "m"(*point));
    *offset = b;
    return weight;
}

/*
 * In a sample of 100 PAL functions, 21 of 51 vadday.x/vmaddz.x pairs
 * have intervening instructions, twice an addiu. SN 2.95.3 -O2 cannot
 * schedule the stack adjustment inside vu0_sum_xyz in L00_005ED460.
 * The product is unchanged and carries the implicit ACC dependency
 * through its tied operand. Use only with no competing ACC operations.
 */
static __inline__ vu0_q vu0_sum_scheduled_xyz(vu0_q v, vu0_q weight) {
    __asm__("vadday.x ACC, %0, %0y" : "+j"(v));
    __asm__("vmaddz.x %0, %0, %1z" : "+j"(weight) : "j"(v));
    return weight;
}

/*
 * A distinct reference lets SN form the unit vector's address before
 * the guard. Only xyz are defined on the zero path. Both projections
 * keep private scratch and discard w, including when a scaled unit
 * vector becomes the right operand of a masked addition or subtraction.
 */
static __inline__ void vu0_finish_unit_direction(vu0_q *vector, vu0_q *saved, vu0_q *cleared,
                                                 vu0_q squared, s32 bits) {
    vu0_q *unit = vector;
    vu0_start_unit(squared, saved);
    if (bits) {
        *unit = vu0_apply_unit_xyz(unit);
    } else {
        vu0_q zero;
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        *vector = *cleared = zero;
    }
}

/*
 * A separate C store moves past the squared-length spill on SN. Two
 * guards in the same PAL sample transfer the sum before storing the
 * axis and the sum. Issuing the store first in L00_005ED460 leaves
 * eight bytes different even with the scheduled reduction.
 */
static __inline__ void vu0_unit_direction(vu0_q *vector, vu0_q *saved, vu0_q *cleared,
                                           vu0_q squared, vu0_q axis) {
    s32 bits;
    __asm__("sqc2 %2, %1\n\tqmfc2 %0, %3" : "=r"(bits), "=m"(*vector) : "j"(axis), "j"(squared));
    vu0_finish_unit_direction(vector, saved, cleared, squared, bits);
}

static __inline__ void vu0_unit_direction_read_first(vu0_q *vector, vu0_q *saved, vu0_q *cleared,
                                                     vu0_q squared, vu0_q axis) {
    s32 bits;
    __asm__("qmfc2 %0, %3\n\tsqc2 %2, %1" : "=r"(bits), "=m"(*vector) : "j"(axis), "j"(squared));
    vu0_finish_unit_direction(vector, saved, cleared, squared, bits);
}

static __inline__ vu0_q vu0_normalize_xyz(vu0_q *v, vu0_q *saved, vu0_q *cleared,
                                           vu0_q squared, vu0_q fallback) {
    vu0_q r;
    if (vu0_begin_normalize(squared, saved)) {
        r = vu0_apply_unit_xyz(v);
        *v = r;
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r) : "0"(fallback));
        *cleared = r;
        *v = r;
    }
    return r;
}

/* Of the PAL vmaddz.x instructions, 2361 reduce into the product.
 * Unlike vu0_sum_xyz this retains its yzw lanes. The same catalogue
 * has 149 sqc2 from VF0, 107 rotates from VF0 and 269 set-x/y sites.
 * SN GCC 2.95.3 -O2 uses COP1 for scalar sums/copies. Synthesising the
 * axis constants in C adds integer or scalar loads and stores.
 */
static __inline__ vu0_q vu0_reduce_xyz(vu0_q product, vu0_q weight) {
    __asm__("vadday.x ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "+j"(product) : "j"(weight));
    return product;
}

/*
 * PAL 38a11e96 has two isolated reductions with an intervening scalar
 * instruction and the result in the product register (L01_004488B8 and
 * L01_00480458). SN 2.95.3 -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3
 * puts SLT after VMADDZ with vu0_reduce_xyz in the latter loop. As in
 * vu0_sum_scheduled_xyz, tie the product across the implicit ACC use.
 * The pair must have no competing ACC operations.
 */
static __inline__ vu0_q vu0_reduce_scheduled_xyz(vu0_q product, vu0_q weight) {
    __asm__("vadday.x ACC, %0, %0y" : "+j"(product));
    __asm__("vmaddz.x %0, %1, %0z" : "+j"(product) : "j"(weight));
    return product;
}

static __inline__ vu0_q vu0_rotated_axis(void) {
    vu0_q v;
    __asm__("vmr32.xyzw %0, $vf0" : "=j"(v));
    return v;
}

static __inline__ void vu0_store_axis(vu0_q *p) {
    __asm__("sqc2 $vf0, %0" : "=m"(*p));
}

/* The resident VU0 microprogram at 0xC60 takes and returns data in
 * VF15, independent of the compiler's allocatable VF bank. We counted
 * 1275 PAL calls with a preceding transfer and an interlocked result
 * through VF15. A plain C sin/cos pair emits calls on SN 2.95.3 -O2.
 * Model the ABI clobber just as for 0xC88 in L01_004BB560.
 */
static __inline__ vu0_q vu0_mp_c60(f32 angle) {
    vu0_q pair;
    __asm__("qmtc2.ni %0, $vf15\n\tvcallms 0xC60\n\tqmfc2.i %0, $vf15"
            : "=r"(pair) : "0"(angle) : "vf15");
    return pair;
}

static __inline__ s32 vu0_bits(f32 scale) {
    union { f32 f; s32 i; } bits;
    bits.f = scale;
    return bits.i;
}

static __inline__ vu0_q vu0_from_float(f32 scale) {
    return vu0_scalar(vu0_bits(scale));
}

/*
 * The PAL vector library also pairs a transfer with its first use.
 * 945 qmtc2 immediately precede vmulx.xyz (550 functions) and 332
 * immediately precede vaddx.z from $vf0 (229 functions).
 * SN GCC 2.95.3 emits scalar mul.s for plain C and schedules unrelated
 * loads between separate operations. The two-instruction forms use
 * a real vector scratch and a sign-extended 32-bit float representation,
 * as in the repository's L01_00495160 and L05_004C3888 vector code.
 */
static __inline__ vu0_q vu0_scale_f(vu0_q v, f32 scale) {
    vu0_q factor;
    s64 bits = *(s32 *)&scale;
    __asm__("qmtc2 %2, %1\n\tvmulx.xyz %0, %0, %1x" : "+j"(v), "=&j"(factor) : "r"(bits));
    return v;
}

static __inline__ vu0_q vu0_set_zf(vu0_q v, f32 z) {
    vu0_q factor;
    s64 bits = *(s32 *)&z;
    __asm__("qmtc2 %2, %1\n\tvaddx.z %0, $vf0, %1x" : "+j"(v), "=&j"(factor) : "r"(bits));
    return v;
}

static __inline__ vu0_q vu0_set_x(vu0_q v, vu0_q x) {
    __asm__("vaddx.x %0, $vf0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q vu0_set_y(vu0_q v, vu0_q y) {
    __asm__("vaddx.y %0, $vf0, %1x" : "+j"(v) : "j"(y));
    return v;
}

static __inline__ vu0_q vu0_add_xyz(vu0_q a, vu0_q b) {
    __asm__("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
    return a;
}

static __inline__ vu0_q vu0_sub_xyz(vu0_q a, vu0_q b) {
    __asm__("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
    return a;
}

/* The hardware vector constant has zero in x, y and z. These forms
 * preserve the untouched lanes of the destination just like the masks
 * above, unlike subtracting from a C literal zero in all four lanes. */
static __inline__ vu0_q vu0_neg_xyz(vu0_q v) {
    __asm__("vsub.xyz %0, $vf0, %0" : "+j"(v));
    return v;
}

static __inline__ vu0_q vu0_set_z(vu0_q v, vu0_q z) {
    __asm__("vaddx.z %0, $vf0, %1x" : "+j"(v) : "j"(z));
    return v;
}

static __inline__ vu0_q vu0_scale_xyz(vu0_q v, vu0_q scale) {
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(scale));
    return v;
}

static __inline__ vu0_q vu0_add_z(vu0_q v, vu0_q delta) {
    __asm__("vaddx.z %0, %0, %1x" : "+j"(v) : "j"(delta));
    return v;
}

static __inline__ vu0_q vu0_sub_z(vu0_q v, vu0_q delta) {
    __asm__("vsubx.z %0, %0, %1x" : "+j"(v) : "j"(delta));
    return v;
}

static __inline__ vu0_q vu0_set_w(vu0_q v, vu0_q other) {
    __asm__("vmove.w %0, %1" : "+j"(v) : "j"(other));
    return v;
}

/*
 * Construct a vector from scalar words or doublewords. PAL 97e47a65 has
 * 3950 pextlw in 792 functions and 2900 pcpyld in 1066. SN 2.95.3 -O2
 * -G8 -fopt-stack accepts two TI operands for __builtin_pextlw/pcpyld,
 * but passing scalar words or doublewords adds daddu/por conversions.
 * A union filled through its scalar array spills via sw/sd and lq.
 * The library uses the low halves of scalar GPRs directly. For operands
 * already in TI mode, use the builtins, which need no conversion there.
 */
static __inline__ u64 vu0_pair(u32 lo, u32 hi) {
    u64 pair;
    __asm__("pextlw %0, %1, %2" : "=r"(pair) : "r"(hi), "r"(lo));
    return pair;
}

/*
 * Pack XY and ZW separately for a constant XYZ vector with W = 0.
 * Of 12330 non-remnant PAL level functions (one copy each), 65 have
 * 90 sites loading X then Y as separate zeros just before pextlw.
 * The opposite order occurs 454 times. For Z followed by pextlw with
 * $zero as W, 89 sites load zero and 81 use lui. None of these loads
 * starts in a delay slot. The final pcpyld can follow a pointer load.
 *
 * SN 2.95.3 -O2 folds the two pextlw_asm(0, 0) calls in L01_004C9FE8
 * into one (108 instead of 124 bytes). Register-only inputs to vu0_pair
 * share a single daddu. vu0_bits(0.0f) adds a transfer from COP1.
 * L01_004EB420 also uses the split pair with 0.5f in Z.
 */
static __inline__ u64 vu0_xy_zero(void) {
    u64 pair;
    s32 x, y;
    __asm__("li %1, 0\n\tli %2, 0\n\tpextlw %0, %2, %1"
            : "=r"(pair), "=r"(x), "=r"(y));
    return pair;
}

/* Z is a constant float word. Keep the immediate at the call site. */
#define vu0_zw_const(z_word)                                             \
    __extension__ ({                                                     \
        u64 pair_;                                                       \
        s32 z_;                                                          \
        __asm__("li %1, %2\n\tpextlw %0, $0, %1"                         \
                : "=r"(pair_), "=r"(z_) : "i"(z_word));                 \
        pair_;                                                           \
    })

/*
 * Load the high word first for pairs of constant float bit patterns.
 * The same PAL scan found 52 adjacent lui/lui/pextlw sites in 38
 * functions and 115 zero/lui/pextlw sites in 92, none starting in a
 * delay slot. SN 2.95.3 -O2 with vu0_pair in func_00479878 shares one
 * lui across three 127.0f lanes and emits daddu for the zero lane.
 */
#define vu0_pair_const(lo_word, hi_word)                                 \
    __extension__ ({                                                     \
        u64 pair_;                                                       \
        s32 hi_, lo_;                                                    \
        __asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %0, %1"            \
                : "=r"(hi_), "=r"(lo_), "=r"(pair_)                     \
                : "i"(hi_word), "i"(lo_word));                          \
        pair_;                                                           \
    })

/*
 * vu0_pair_const_q(lo_word, hi_word): vu0_pair_const as a quadword, to be
 * joined by pcpyld_asm. The allocator ranks a register by its size too, and
 * retail has both: of the 19 functions that use vu0_pair_const, 11 no longer
 * match with a quadword there.
 * SN 2.95.3, tested 2026-12-24, differing words with vu0_pair_const and
 * vu0_pack: func_005185D0 8, func_L00_0068E1C0 5, registers only; 0 with
 * this one.
 */
#define vu0_pair_const_q(lo_word, hi_word)                               \
    __extension__({                                                      \
        vu0_q pair_;                                                     \
        s32 hi_, lo_;                                                    \
        __asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %0, %1"            \
                : "=r"(hi_), "=r"(lo_), "=r"(pair_)                      \
                : "i"(hi_word), "i"(lo_word));                           \
        pair_;                                                           \
    })

static __inline__ vu0_q vu0_pack(u64 xy, u64 zw) {
    vu0_q v;
    __asm__("pcpyld %0, %1, %2" : "=r"(v) : "r"(zw), "r"(xy));
    return v;
}

static __inline__ vu0_q vu0_upper(u64 zw) {
    vu0_q v;
    __asm__("pcpyld %0, %1, $0" : "=r"(v) : "r"(zw));
    return v;
}

/*
 * Build (0, 0, 0, W) where the low 16 bits of W's IEEE word are zero.
 * The argument is the constant high half of that word, including its sign.
 * PAL 38a11e96 has 65 such sites: the
 * LUI and DSLL32 are adjacent with distinct registers. PCPYLD follows
 * immediately at 23 sites, one instruction later at 38, and later at 4.
 * QMTC2 and VMOVE.W consume the packed value. Keep those moves schedulable.
 *
 * With SN 2.95.3 -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2, passing
 * (u64)0x4080 << 48 to vu0_upper folds to a DLI (ori 0x8100 and
 * dsll32 by 15 in the same register). The 0x40C0 case gives 0x8180.
 * A float-word union either folds too or incurs a transfer via COP1.
 * Keeping only the shift in asm lets the RA spill split this pair.
 * See func_L41_003BC268 and func_L00_005864F8 for both placements.
 * The outputs are listed in the order they are written: with zw first
 * func_L01_004103C8 has 6 words with $v0 and $v1 exchanged (2026-12-24).
 */
static __inline__ vu0_q vu0_w_const(u16 high) {
    u64 zw;
    u32 bits;
    __asm__("lui %0, %2\n\tdsll32 %1, %0, 0"
            : "=r"(bits), "=r"(zw) : "i"((u32)high));
    return vu0_upper(zw);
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

/*
 * PAL SCES_532.85, 14548 distinct catalogued .text functions, one copy
 * each. All 565 abs.s instructions are outside delay slots. SN cc1 -O2
 * puts abs.s in the jr slot for both "return fabsf(x)" and the builtin.
 * The conditional x < 0.0f ? -x : x gives a compare and a branch instead.
 * The single FP instruction here keeps the placement used by the game,
 * as in rac3-decomp's fabs_asm.
 */
static __inline__ f32 fabs_asm(f32 x) {
    f32 r;
    __asm__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/*
 * sqrt_asm(x): a bare sqrt.s, the twin of fabs_asm; rac3-decomp has the same
 * helper. US listings (each function name once): 131 sqrt.s in 94 functions,
 * none in a delay slot. SN cc1 gives a bare sqrt.s from C only with
 * -ffast-math; without it a compare and a call of sqrtf stand beside it, as
 * in func_00473F28, which keep the C form.
 * SN 2.95.3, tested 2026-12-24, the same C with only the roots changed:
 *   A func_L02_003C58D8, B func_0048B0A0
 *                                        A     B
 *   this helper                          0     0
 *   __builtin_sqrtf                   size     -
 *   __builtin_sqrtf, -ffast-math      size    19 words or more
 * func_L02_003C58D8, func_0048B0A0.
 */
static __inline__ f32 sqrt_asm(f32 x) {
    f32 r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/*
 * The same PAL scan finds two adjacent cvt.w.s / cvt.s.w pairs, both
 * converting back in place, neither in a delay slot (00477FA8 and
 * L01_0044E418). SN cc1 -O2 inserts mfc1 and mtc1 for (f32)(s32)x,
 * also when the result is subtracted from x. Keep the word in the FPU.
 */
static __inline__ f32 trunc_float_asm(f32 x) {
    f32 r;
    __asm__("cvt.w.s %0, %1\n\tcvt.s.w %0, %0" : "=f"(r) : "f"(x));
    return r;
}

/*
 * dist2_asm(a, b): the voice codec's squared distance of two 2D points, through the FPU's
 * accumulator. No compiler here emits mula.s or the three-operand madd.s. SCUS_974.65 has
 * mula.s $f0, $f0 twice in all its code, both in these eight instructions with these registers:
 * func_00149C70 and func_00149E60. Volatile, as retail keeps the block whole at the top of the
 * loop and the stores to a point stay before it. rac3-decomp has the same helper.
 */
static __inline__ f32 dist2_asm(const f32 *a, const f32 *b) {
    f32 d;
    __asm__ __volatile__(
        "lwc1 $f1, 0(%1)\n\t"
        "lwc1 $f0, 0(%2)\n\t"
        "lwc1 $f2, 4(%1)\n\t"
        "sub.s $f0, $f1, $f0\n\t"
        "lwc1 $f1, 4(%2)\n\t"
        "mula.s $f0, $f0\n\t"
        "sub.s $f0, $f2, $f1\n\t"
        "madd.s %0, $f0, $f0"
        : "=f"(d) : "r"(a), "r"(b) : "$f0", "$f1", "$f2");
    return d;
}

/*
 * vu0_word(f): a float's word through an mfc1 of its own.
 * vu0_move_x(f): the quadword whose x lane is a float, `mfc1 r, f` and
 * `qmtc2 r, vf` as two asms. Retail has over 500 direct mfc1 / qmtc2 pairs,
 * often with other instructions between the two (the resize helper below:
 * 688 sites with mfc1, lqc2, vmove, qmtc2 and 625 with mfc1, lqc2, qmtc2,
 * vmove). SN cc1's own mfc1, which vu0_bits makes, has a latency of two
 * cycles, so the scheduler puts it one slot late; an asm has a latency of
 * one. Tested 2026-12-22 on func_L00_0061AE38: vu0_from_float, vu0_bits
 * with qmtc2 and a plain float "r" operand leave 2 to 5 words different, a
 * union goes through the stack (swc1, lqc2). One asm holding both
 * instructions cannot give retail's split pairs.
 * vu0_move_x: func_L00_0061AE38. vu0_word:
 * func_L00_0060EEB0.
 */
static __inline__ s32 vu0_word(f32 value) {
    s32 bits;
    __asm__("mfc1 %0, %1" : "=r"(bits) : "f"(value));
    return bits;
}

static __inline__ vu0_q vu0_move_x(f32 value) {
    vu0_q x;
    s32 bits;
    __asm__("mfc1 %0, %1" : "=r"(bits) : "f"(value));
    __asm__("qmtc2 %1, %0" : "=j"(x) : "r"(bits));
    return x;
}

/*
 * vu0_float_x(f): the same quadword through a second general register,
 * `mfc1 a, f; daddu b, a, $zero; qmtc2 b, vf`. Retail has the three
 * adjacent 919 times. SN cc1 drops the copy: tested on
 * func_L07_0053F810, vu0_from_float and vu0_scalar(vu0_bits(f)) leave 13
 * words different, vu0_move_x and vu0_scalar(vu0_word(f)) are one word
 * short and an unsigned word two words long. The operand is the float
 * itself, so that the reload makes the mfc1: with vu0_bits(f), a union or
 * an mfc1 asm, func_004236D0 keeps 4 words different (mfc1 in a0, not v1),
 * with vu0_scale_f more than 8.
 * func_L07_0053F810, func_004236D0.
 */
static __inline__ vu0_q vu0_float_x(f32 value) {
    vu0_q x;
    __asm__("move %0, %1" : "=r"(x) : "r"(value));
    return x;
}

/*
 * vu0_const_x(word): the quadword whose x lane is a constant float, from
 * its IEEE word (`lui; ori` or `lui` into the register that qmtc2 reads).
 * vu0_scalar(word) makes a 64-bit constant and widens it, so the register
 * and the order differ (tested 2026-12-22: 2 words in func_L00_0060BE08, 3
 * in func_L00_0060A498, 7 in func_L01_005C8910); a union spills to the
 * stack and a cast load reads the constant pool. A macro, because the word
 * must stay an immediate.
 * func_L00_0060A498, func_L00_0060BE08, func_L00_00610708,
 * func_L01_005C8910.
 */
#define vu0_const_x(word)                                 \
    __extension__({                                       \
        vu0_q x_;                                         \
        __asm__("li %0, %1" : "=r"(x_) : "i"(word));      \
        x_;                                               \
    })

/*
 * vu0_load_x(field): the quadword whose x lane is a float in memory, `lw`
 * straight into the register that qmtc2 reads. With vu0_scalar(field) the
 * load is a 32-bit pseudo that is widened after it: tested 2026-12-22, 4
 * words differ in func_L00_0060B208 (vf1 and vf2 change places) and 8 in
 * func_L00_00616158. A macro, so that the operand is the field itself.
 * func_L00_0060B208, func_L00_00616158.
 */
#define vu0_load_x(value)                                 \
    __extension__({                                       \
        vu0_q x_;                                         \
        __asm__("lw %0, %1" : "=r"(x_) : "m"(value));     \
        x_;                                               \
    })

/*
 * vu0_w_bits(word): (0, 0, 0, W) from W's constant IEEE word, `lui r;
 * (ori r;) dsll32 r2, r, 0` and the pcpyld of vu0_upper. vu0_w_const takes
 * only a word whose low half is zero and shifts in one register; a plain
 * (u64)word << 32 folds to a one-register DLI. Retail loads the word in
 * one register and shifts it into another: 145 sites with lui 0x3F80, 79
 * with li 0, more than 55 with lui and ori.
 * The outputs are listed in the order they are written, as in vu0_w_const:
 * with zw_ first func_L01_003CC830 has 6 words with $v0 and $v1 exchanged;
 * all other users match with both orders (2026-12-24).
 * func_00492248, func_L00_00614718, func_L01_005C3278, func_L41_00415C00.
 */
#define vu0_w_bits(word)                                  \
    __extension__({                                       \
        u64 zw_;                                          \
        s32 bits_;                                        \
        __asm__("li %0, %2\n\tdsll32 %1, %0, 0"           \
                : "=r"(bits_), "=r"(zw_) : "i"(word));    \
        vu0_upper(zw_);                                   \
    })

/*
 * vu0_turn(v, m): v turned by the three rows of m, v.x * m[0] + v.y * m[1]
 * + v.z * m[2], plus v.w in w. Four asms, one per instruction.
 * acc stands for ACC, the accumulator that vmulax writes, vmadday and
 * vmaddaz read and write, and vmaddw reads. GCC has no name for it, so the
 * operand states the real dependency. No instruction names acc, and no code
 * comes from it. It sits in LO, which nothing around it uses: as a float in
 * an FPU register it takes $f0 from the code around it, and
 * func_L01_0052DA08 then differs in 2 words. HI gives the same bytes.
 *
 * US listings (main, frontbin and levels, each function name once): 356
 * sites. At 339, in 218 functions, other instructions stand between the
 * four; at 145 they are not only loads of the rows (addiu, lui, ld, sq,
 * qmtc2). At 17 sites the four are adjacent.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing words, "size" where the length differs:
 *   A func_0043F1A8, B func_0046C978, C func_0047AAE8, D func_00432668,
 *   E func_L01_0059F1A8, F func_L01_00432FC8
 *                               A     B     C     D     E     F
 *   this helper                 0     0     0     0     0     0
 *   one asm of all four        14     9    12    17  size    18
 *   vu0_rotate_resident        13    11    12    17  size    17
 *   four asms, "+j"(v)          9    13    10     2    11    18
 *   four asms, no acc          20    18     4    10    10  size
 *   acc as s32 in "r"           7     0     5     0     0    12
 * One asm needs every row loaded before it. "+j"(v) makes v an output of
 * each step, which it is not, and changes where its load or qmtc2 goes. An
 * asm without outputs is volatile and stops the scheduler.
 * The six functions above, func_L00_00584BA8, func_L01_00479590.
 */
static __inline__ vu0_q vu0_turn(vu0_q v, const vu0_q *m) {
    vu0_q r;
    s32 acc;
    __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
    __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
    __asm__("vmaddw.xyzw %0, $vf0, %2w" : "=&j"(r) : "l"(acc), "j"(v));
    return r;
}

/*
 * vu0_turn_self(v, m): vu0_turn with the result in v's own register.
 * vu0_turn cannot give that: its result is early-clobber, because v is read
 * by all four steps. With "=j" there, 12 of its 13 users that were tested
 * no longer match.
 * US listings (each function name once): the last step is vmaddw rX, vf0,
 * rXw at 59 sites in 45 functions, another register at 332.
 * func_L00_006C81E0 (exact with it, tested 2026-12-24).
 */
static __inline__ vu0_q vu0_turn_self(vu0_q v, const vu0_q *m) {
    s32 acc;
    __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
    __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
    __asm__("vmaddw.xyzw %0, $vf0, %0w" : "+j"(v) : "l"(acc));
    return v;
}

/*
 * vu0_sum_slot_xyz(v, weight, slot): x + y + weight.x * z of v in the x
 * lane, like vu0_sum_xyz, in two asms. slot is the caller's own quadword,
 * the one that the sum is stored to next. It stands for
 * ACC between vadday and vmaddz: no instruction names it.
 *
 * US listings (each function name once): 4195 vadday.x / vmaddz.x pairs.
 * At 1491 other instructions stand between the two, so one asm cannot give
 * them; 2704 are adjacent.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only the sum changed;
 * differing words in func_L01_004FDAA0 and func_L00_00589308:
 *   this helper                 0     0
 *   vu0_sum_xyz                 7     2
 *   vu0_sum_scheduled_xyz       5    10
 *   vu0_reduce_xyz              6     5
 *   vu0_reduce_scheduled_xyz    4     4
 *   ACC as f32 in "f"           0     4
 *   ACC as s32 in "r"           4     0
 * func_L01_004FDAA0, func_L00_00589308.
 */
static __inline__ vu0_q vu0_sum_slot_xyz(vu0_q v, vu0_q weight, vu0_q *slot) {
    vu0_q sum;
    __asm__("vadday.x ACC, %1, %1y" : "=m"(*slot) : "j"(v));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "m"(*slot));
    return sum;
}

/*
 * vu0_sum_acc(v, weight, acc): the same sum with ACC in LO, as in vu0_turn.
 * acc is an s32 of the caller, one for all sums of the function, like vf15
 * of vu0_call_c60. One variable keeps the sums in order: with one each GCC
 * overlaps two sums and saves LO (mflo, mtlo). A macro, because a copy of
 * acc would lose the order again.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only the sum changed;
 * differing words, "size" where the length differs, "-" not tested:
 *   A func_0048B0A0 (three sums), B func_L01_00414C58 (three),
 *   C func_L00_00590790, D func_L01_004954B8, E func_L00_005D4570,
 *   F func_L00_0060BAE0 (D to F in bytes)
 *                               A     B     C     D     E     F
 *   this helper                 0     0     0     0     13    5
 *   acc of each sum's own    size  size     0     0     8     5
 *   vu0_sum_slot_xyz           13     6     3     6     0     0
 *   vu0_sum_xyz              size     -     8    10     -     -
 * E and F show that vu0_sum_slot_xyz stays right for some places.
 * func_0048B0A0, func_L01_00414C58, func_L00_00590790, func_L01_004954B8,
 * func_0041D120, func_004861E8.
 */
#define vu0_sum_acc(v, weight, acc)                                          \
    __extension__({                                                          \
        vu0_q sum_, v_ = (v), weight_ = (weight);                            \
        __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_));              \
        __asm__("vmaddz.x %0, %1, %2z"                                       \
                : "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc));             \
        sum_;                                                                \
    })

/*
 * vu0_turn4(v, m): v by the four rows of m, v.x * m[0] + v.y * m[1]
 * + v.z * m[2] + v.w * m[3]. As in vu0_turn, one asm per instruction and
 * acc stands for ACC: no instruction names it and no code comes from it.
 * Row 3 is read through m inside the helper; passed in as a fourth vector
 * it comes from another base register (func_00524BF0: 20 words).
 *
 * US listings (each function name once): 702 sites. At 680, in 249
 * functions, other instructions stand between the four, at 480 of those not
 * only loads of the rows. At 22 sites the four are adjacent.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing words, "size" where the length differs, "error" where it does
 * not compile: A func_0051FC38, B func_00524BF0, C func_00524DC0
 *                               A     B     C
 *   this helper                 0     0     0
 *   one asm of all four     error error error  (five vectors, vf0 to vf4)
 *   vu0_transform            size  size  size
 *   four asms, "+j"(v)         10    19    19
 *   four asms, no acc           2    26    26
 *   acc as s32 in "r"           0  size  size
 *   result as "=&j"             0     6     6
 * func_0051FC38, func_00524BF0, func_00524DC0.
 */
static __inline__ vu0_q vu0_turn4(vu0_q v, const vu0_q *m) {
    vu0_q r;
    s32 acc;
    __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
    __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
    __asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r) : "l"(acc), "j"(m[3]), "j"(v));
    return r;
}

/*
 * vu0_xy_floats(x, y), vu0_pair_floats(lo, hi), vu0_z_float(z) and
 * vu0_w_float(w): float variables in the lanes of a quadword. They are
 * vu0_xy_zero, vu0_pair_const, vu0_zw_const and vu0_w_bits for a variable.
 * The operands are the floats themselves, so that reload makes the mfc1.
 *
 * The scratch outputs do nothing: no instruction in the text names them and
 * nothing reads them. They are here because retail leaves exactly two free
 * registers unused at a pair and one at a z or w lane, and an output is what
 * keeps reload off a register. The helpers for constants have outputs of
 * the same number (vu0_pair_const, vu0_xy_zero: two; vu0_zw_const,
 * vu0_w_bits: one), where they hold the words. That retail used one macro
 * for both is a guess; the register counts are measured.
 *
 * US listings (main, frontbin and levels, each function name once): 1524
 * pextlw of two registers from mfc1, in 562 functions; 94 of $zero and one
 * such register, in 70; 242 dsll32 by 32 of one, before pcpyld with $zero,
 * in 181, always into a second register.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing words, "size" where the length differs.
 * Pairs: A func_L01_0041C868, B func_004FE8D8, C func_L01_0059EFC8 (8 words
 * of C differ for another reason, so 8 is its best):
 *                              A     B     C
 *   vu0_xy_floats              0     3     8
 *   vu0_pair_floats            3     0    11
 *   x first, no scratch        5     6    15
 *   x first, one               2     2    11
 *   x first, three             2     2    11
 *   high first, no scratch     6     6    15
 *   high first, one            3     3    11
 *   high first, three          3     3    11
 *   vu0_pair(vu0_word())       8    13    15
 *   vu0_pair(vu0_bits())       6    16    15
 * Two orders are needed: the first operand gets the first register, A and C
 * match only with x first, B only with the high word first. The helpers for
 * constants differ in the same way (vu0_xy_zero loads x first,
 * vu0_pair_const the high word). Vectors of a length at an angle, as in B,
 * take the high word first. The place of the result among the outputs
 * matters in A: listed first, 4 words differ.
 *
 * Lanes: A and C as above, D func_L00_0061A3E0, E func_00478E28:
 *                              A z   C z   D w   E w
 *   one scratch output          0     8     0     0
 *   none                        2    10     5     0
 *   two                         0    10     5     0
 *   three                       0    12     5     0
 *   vu0_upper(vu0_word() << 32)             5     3
 *   vu0_upper(vu0_bits() << 32)            17  size
 * func_L01_0041C868, func_004FE8D8, func_L00_0061A3E0, func_00478E28.
 */
static __inline__ u64 vu0_xy_floats(f32 x, f32 y) {
    u64 pair;
    s32 a, b;
    __asm__("pextlw %2, %4, %3" : "=r"(a), "=r"(b), "=r"(pair) : "r"(x), "r"(y));
    return pair;
}

static __inline__ u64 vu0_pair_floats(f32 lo, f32 hi) {
    u64 pair;
    s32 a, b;
    __asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo));
    return pair;
}

/* The high doubleword (z, 0) of vu0_pack. */
static __inline__ u64 vu0_z_float(f32 z) {
    u64 pair;
    s32 a;
    __asm__("pextlw %1, $0, %2" : "=r"(a), "=r"(pair) : "r"(z));
    return pair;
}

/* The quadword (0, 0, 0, w). */
static __inline__ vu0_q vu0_w_float(f32 w) {
    u64 zw;
    s32 a;
    __asm__("dsll32 %1, %2, 0" : "=&r"(a), "=r"(zw) : "r"(w));
    return vu0_upper(zw);
}

/*
 * vu0_root2_x(): the square root of 2 (0x3FB504F3) in the x lane, `lui r`,
 * `ori r, r` and `qmtc2 r, vf` as three asms on one variable.
 *
 * US listings (main and levels, each function name once): `lui; ori; qmtc2`
 * through one register has other instructions between lui and ori at 183
 * sites for this constant (18 adjacent) and at 4 sites for all other
 * constants together. Retail builds it again at every use, also three times
 * in a row in func_L01_00651CE0, and never shares it.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only the constant changed;
 * size in bytes (disc 152 and 156):
 *   A func_L01_00651CE0, B func_L01_0046AEB0
 *                                      A     B
 *   this helper                      152   156  (both match)
 *   vu0_const_x(0x3FB504F3)          168   172
 *   vu0_scalar(0x3FB504F3)           120   124
 *   vu0_float_x(1.41421354f)         132   136
 *   vu0_move_x(1.41421354f)          128   132
 * In A, an s32 constant with qmtc2 and `w = 0x3FB50000; w |= 0x4F3` in C are
 * 120 too: cse makes one constant of the three. It cannot share a value
 * that a second instruction changes in place.
 */
static __inline__ vu0_q vu0_root2_x(void) {
    vu0_q x;
    s32 word;
    __asm__("lui %0, 0x3FB5" : "=r"(word));
    __asm__("ori %0, %0, 0x4F3" : "+r"(word));
    __asm__("qmtc2 %1, %0" : "=j"(x) : "r"(word));
    return x;
}

/*
 * vu0_spin(v, q): v turned by the quaternion q, already scaled by the square
 * root of 2: vu0_rotate_quat in six asms, one per instruction. acc stands
 * for ACC, as in vu0_turn: no instruction names it and no code comes from it.
 * It is in LO: with a float for each call GCC mixed the steps of two calls
 * in a row, which is wrong code. One register cannot hold two at once.
 *
 * US listings (each function name once): 402 sites in 52 functions. At 374,
 * in 45 functions, other instructions stand between the six (qmtc2, vmulx,
 * lui, ori, lqc2, sqc2); 28 are adjacent.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing words:
 *   A func_L01_00651CE0, B func_L01_0046AEB0
 *                                      A     B
 *   this helper                        0     0
 *   vu0_rotate_quat (one asm)         34    33
 *   ACC order through "+j"(v), "+j"(t) 10   10
 *   acc as s32 in "r"                  2     2
 * func_L01_00651CE0, func_L01_0046AEB0.
 *
 * Each step after the first reads and writes acc ("+l"), the vopmsub into t
 * too. With acc only passed on ("0"(acc), read by vopmsub) all other users
 * are exact as well, but func_004EA8D0, which has a vu0_spin and a
 * vu0_spin_back, has 16 bytes wrong (2026-12-24).
 */
static __inline__ vu0_q vu0_spin(vu0_q v, vu0_q q) {
    vu0_q t;
    s32 acc;
    __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(q), "j"(v));
    __asm__("vmaddaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(v), "j"(q));
    __asm__("vopmsub.xyz %0, %2, %3" : "=j"(t), "+l"(acc) : "j"(v), "j"(q));
    __asm__("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q), "j"(t));
    __asm__("vmaddaw.xyz ACC, %1, $vf0w" : "+l"(acc) : "j"(v));
    __asm__("vopmsub.xyz %0, %1, %2" : "+j"(v) : "j"(t), "j"(q), "l"(acc));
    return v;
}

/*
 * vu0_spin_back(v, q): v turned by the quaternion q the other way round, q
 * already scaled by the square root of 2: vu0_spin with vmsubaw for vmaddaw
 * in the first half, and like it six asms with ACC in LO.
 *
 * US listings (each function name once, frontbin included): 99 sites in 64
 * functions; vu0_spin's order has 267 in the same listings. At 22, in 17
 * functions, other instructions stand between the six (vmulx, lqc2, sqc2,
 * lui, addiu, vmove); 77 are adjacent.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing words, "size" where the length differs:
 *   A func_0041D120, B func_004861E8 (the six are adjacent in both, so
 *   they do not tell one asm from six; the 22 sites above do)
 *                                      A     B
 *   this helper                        0     0
 *   the six in one asm                 0     0
 *   ACC as f32 in "f", s32 in "r"      0     0
 *   ACC order through "+j"(v), "+j"(t) size  size
 *   vmaddaw (vu0_spin)                 1     1
 * func_0041D120, func_004861E8.
 *
 * Each step after the first reads and writes acc ("+l"), the vopmsub into t
 * too. With acc only passed on ("0"(acc), read by vopmsub) all other users
 * are exact as well, but func_004EA8D0, which has a vu0_spin and a
 * vu0_spin_back, has 16 bytes wrong (2026-12-24).
 */
static __inline__ vu0_q vu0_spin_back(vu0_q v, vu0_q q) {
    vu0_q t;
    s32 acc;
    __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(q), "j"(v));
    __asm__("vmsubaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(v), "j"(q));
    __asm__("vopmsub.xyz %0, %2, %3" : "=j"(t), "+l"(acc) : "j"(v), "j"(q));
    __asm__("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q), "j"(t));
    __asm__("vmaddaw.xyz ACC, %1, $vf0w" : "+l"(acc) : "j"(v));
    __asm__("vopmsub.xyz %0, %1, %2" : "+j"(v) : "j"(t), "j"(q), "l"(acc));
    return v;
}

/*
 * vu0_call_c60(angle, vf15): the VU0 microprogram at 0xC60, which takes an
 * angle in vf15.x and leaves its sine in x and its cosine in y of vf15.
 * vu0_sin_cos(angle, pair, vf15): the two as floats, pair[0] the sine.
 * They take the place of vu0_mp_c60, which is one asm for the whole call.
 *
 * vf15 is an s32 of the caller, one for all calls in the function. It
 * stands for the register between the transfer and the call, as slot stands
 * for ACC in vu0_sum_slot_xyz: no instruction names it, no code comes from
 * it and it takes no stack. It is one variable because the order of two
 * calls matters. GCC does not order two clobbers of a register, so with a
 * variable of each call's own the second qmtc2 can move above the first
 * vcallms (func_004FE850, wrong code). One variable, written by qmtc2 and
 * read by vcallms, states the order. For the same reason these are macros:
 * through a pointer GCC writes a copy, and the order can be lost again. The
 * variable is in HI ("h") so that it takes no general, FPU or VU register.
 *
 * US listings (each function name once): 1571 calls in 583 functions. At
 * 1127 other instructions stand between qmtc2 and vcallms (mtc1, mfc1,
 * addiu, lqc2, mul.s, pextlw), so one asm cannot give them; at 433 the two
 * are adjacent. The word goes out and the result comes back in the same
 * general register, also where that register holds something else during the
 * call, so it is one variable and not a tied operand. Of 1168 prot3w that
 * read the cosine, 985 are apart from their mtc1, so vec_y does not fit.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing words, "size" where the length differs:
 *   A func_004FE8D8, B func_L01_005900D8, C func_L01_005ABD28,
 *   D func_00493040
 *                                    A     B     C     D
 *   these helpers                    0     0     0     0
 *   vu0_mp_c60                    size  size  size  size
 *   two asms, clobbers of vf15 only 10    26    25     9
 *   vf15 in "j" or "f"               0     0     5     0
 *   vf15 in "r"                     10    19     0     4
 *   vf15 on the stack                3    10    12    16
 *   mfc1 by vu0_word                11    22    15    11
 *   vec_y for the cosine             2     2  size     6
 * func_004FE8D8, func_L01_005900D8, func_L01_005ABD28, func_00493040.
 *
 * "lo" on the vcallms: LO stands for ACC in vu0_turn, vu0_cross_xyz and the
 * others, and the call stays ahead of a later vmulax, as if the program
 * wrote ACC. Without it func_L05_004A0440 has 4 words in another order; all
 * other users are exact both ways.
 */
#define vu0_call_c60(angle, vf15)                                            \
    __extension__({                                                          \
        vu0_q lanes_;                                                        \
        __asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle));                  \
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15");   \
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15"                         \
                : "=r"(lanes_), "=h"(vf15) : "h"(vf15) : "vf15", "lo");      \
        lanes_;                                                              \
    })

static __inline__ void vu0_lanes_xy(vu0_q lanes, f32 *pair) {
    vu0_q y;
    pair[0] = vec_x(lanes);
    __asm__("prot3w %0, %1" : "=r"(y) : "r"(lanes));
    pair[1] = vec_x(y);
}

#define vu0_sin_cos(angle, pair, vf15) vu0_lanes_xy(vu0_call_c60(angle, vf15), pair)

/*
 * vu0_c60_free_acc(angle, vf15): vu0_call_c60 without the "lo" clobber. The
 * program 0xC60 leaves ACC alone, and this form says so: the call is not
 * ordered against a later vmulax. Take vu0_call_c60 first. func_L05_004A0440
 * needs it (4 words in another order without the clobber); func_L01_00599C28
 * (872 bytes) needs this one: with the clobber each call has one dependent
 * more, ties in the second scheduling pass with the mtc1 of the second sine
 * and goes first, on the disc the mtc1 does.
 * SN 2.95.3, tested 2026-12-24, func_L01_00599C28: this helper 0,
 * vu0_call_c60 12 bytes (3 words in another order), vu0_c60_acc further off.
 */
#define vu0_c60_free_acc(angle, vf15)                                        \
    __extension__({                                                          \
        vu0_q lanes_;                                                        \
        __asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle));                  \
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15");   \
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15"                         \
                : "=r"(lanes_), "=h"(vf15) : "h"(vf15) : "vf15");            \
        lanes_;                                                              \
    })

/*
 * vu0_sqrt_slot_x(sum, slot): the square root of sum's x lane, like
 * vu0_sqrt_x, one step per statement. slot is the caller's quadword that
 * keeps the squared length. vaddq names it because GCC has no name for Q,
 * the register that holds the root: it states that this root belongs to
 * this sum. Without it GCC takes two vaddq for equal and drops the second.
 * The slot is stored by plain C.
 * vsqrt and vwaitq have no output, because they write only Q. GCC treats an
 * asm without outputs as volatile: it keeps such statements in source order,
 * never drops them, and forgets known values at them.
 * Call it from an inline length helper that owns the slot (vu0_q saved[2],
 * the root goes to saved[1]). With an array of the calling function itself,
 * GCC copies its address to a register first, one word too many.
 *
 * US listings (each function name once): 1253 vsqrt / vwaitq / vaddq.
 *   925 in 531 functions: vsqrt, sqc2, vwaitq, vaddq in a row; that shape
 *       alone does not tell this helper from vu0_sqrt_x
 *   314 in 225 functions: something else between them, 238 of these between
 *       vwaitq and vaddq; one asm cannot give them
 *    14 without the store
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing words, "size" where the length differs:
 *   A func_L00_006BECA0, B func_L00_00591440, C func_L41_0044DC18,
 *   D func_L01_005D4C40 (two roots in one expression), E func_L00_005D4570,
 *   F func_L00_0060EEB0, G func_L01_004BDBD8 (a block of four in a row)
 *                               A     B     C     D     E     F     G
 *   this helper                 0     0     0     0     0     0     7
 *   without the "m" operand     0     0     0  size  size     0     7
 *   vu0_sqrt_x                 21    11    47  size  size  size     0
 *   vsqrt and store in one      0     0     0  size  size     0     7
 *   vwaitq and vaddq in one  size     3    11  size    46  size     7
 *   vsqrt with "=m"(*slot)   size  size  size  size  size  size  size
 * G shows that vu0_sqrt_x stays right for some places.
 * func_L01_005D4C40, func_L00_005D4570, func_L00_006BECA0,
 * func_L00_00591440, func_L41_0044DC18, func_L00_0060EEB0.
 */
static __inline__ vu0_q vu0_sqrt_slot_x(vu0_q sum, vu0_q *slot) {
    vu0_q root;
    __asm__("vsqrt Q, %0x" : : "j"(sum));
    *slot = sum;
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "m"(*slot));
    return root;
}

/*
 * vu0_sqrt_open_x(sum, saved): vu0_sqrt_slot_x for the places where retail
 * moves other instructions between vsqrt and vwaitq. saved is the caller's
 * own vu0_q[2]. The second quadword, which the caller fills with the root
 * next, stands for Q, so vsqrt has an output and is not a barrier to the
 * scheduler, as an asm without outputs is.
 *
 * US listings (each function name once), what stands between vsqrt and
 * vwaitq: at 1183 sites in 623 functions nothing or the store of the sum;
 * at 79 sites in 69 functions something else (mtc1 23, pextuw 17, swc1 10).
 *
 * SN 2.95.3, tested 2026-12-24, func_L41_00418CE8 with only this body
 * changed; bytes that differ:
 *   this helper                              0
 *   Q as s32 in "h" or "l"                   0
 *   vu0_sqrt_slot_x                         19
 *   "=m"(saved[0])                        size
 * func_L41_00418CE8.
 */
static __inline__ vu0_q vu0_sqrt_open_x(vu0_q sum, vu0_q *saved) {
    vu0_q root;
    __asm__("vsqrt Q, %1x" : "=m"(saved[1]) : "j"(sum));
    saved[0] = sum;
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "m"(saved[1]));
    return root;
}

/*
 * vu0_sum_lo_xyz(v, weight): vu0_sum_slot_xyz with ACC in LO, so that no
 * store stands in the way of a later load.
 */
static __inline__ vu0_q vu0_sum_lo_xyz(vu0_q v, vu0_q weight) {
    vu0_q sum;
    s32 acc;

    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "l"(acc));
    return sum;
}

/*
 * vu0_resize_copy(v, length): v scaled to a length, a zero vector stays
 * zero. The vector is copied first, the copy is squared and the result is
 * built in it; the taken arm copies v again. Both copies are plain C. state
 * stands for Q between vrsqrt and vwaitq and sits in HI, as in
 * vu0_resize_at: no instruction names it.
 *
 * vu0_resize_start is a macro because its asms must stand on one source
 * line. With @divpad the build puts two nops before a vrsqrt that starts a
 * source line, one if it is the second instruction and none if it is the
 * third. US listings (each function name once), vrsqrt with a length:
 *   `mfc1; qmtc2; vrsqrt` in a row        34 sites, 32 without a nop
 *   `qmtc2; vrsqrt`, mfc1 further up      80 sites, one nop at all 80
 *   something else before vrsqrt        1312 sites, 1182 with two nops
 * So retail's mfc1, qmtc2 and vrsqrt share a line, and the scheduler moves
 * them apart: one asm of all three cannot give the second and third row.
 * qmfc2 of the sum before vrsqrt (161 sites) or after it (1351) is the
 * scheduler's work too: the length is ready late or early.
 *
 * US listings, sites of `vrsqrt` with a length: 885 in 467 functions have
 * this shape (vmove r, v; vmul p, r, r; in the taken arm vmove r, v again),
 * 336 square v itself (vu0_resize_at into the same variable).
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing words, "size" where the length differs:
 *   A func_00423218, B func_0042BD60, C func_0053CF60, D func_00495148,
 *   E func_L01_00460408, F func_L01_005A5A08
 *                                    A     B     C     D     E     F
 *   this helper                      0     0     0     0     0     0
 *   vu0_square(r)                    0     0     0     0     0    15
 *   the length moved first, on
 *     its own line (vu0_move_x)      0     0     0  size  size     0
 *   vrsqrt on its own line           0     0     0  size  size     0
 *   mfc1, qmtc2, vrsqrt as one asm size  size  size    10    15  size
 *   vu0_sum_xyz                     10  size     7     6     6  size
 *   vu0_sum_scheduled_xyz            8  size     7     0    10  size
 *   vu0_copy for the first copy     12     8     4     8     4     0
 * The six functions above, func_L15_004EA890, func_004333C0, func_004946A8,
 * func_L00_005684C0, func_L02_003FBBB8, func_L07_00405D28,
 * func_L08_003EBF70, func_L01_004B4290, func_L01_0041C110.
 *
 * ACC of the sum in LO, not in the slot: with the slot vadday is a store for
 * the scheduler and func_L41_00412A88 has 6 words wrong; the 26 other users
 * are exact both ways (2026-12-24).
 */
#define vu0_resize_start(v, length, weight, r, sum, state)                    \
    {                                                                         \
        vu0_q product, scale;                                                 \
        s32 word;                                                             \
        __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));                    \
        __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));                 \
        r = v;                                                                \
        product = vu0_mul(r, r);                                             \
        sum = vu0_sum_lo_xyz(product, weight);                                \
        __asm__("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(scale), "j"(sum));   \
    }

static __inline__ vu0_q vu0_resize_copy(vu0_q v, f32 length) {
    vu0_q weight = vu0_ones();
    vu0_q r, sum;
    vu0_q saved[2];
    s32 bits, state;

    vu0_resize_start(v, length, weight, r, sum, state);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(state));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/*
 * vu0_load_pair(lo, hi): two words in memory as the low half of a
 * quadword, `lw hi; lw lo; pextlw`, one asm. It is vu0_load_x for two
 * words. Particle updates build a vector from three fields and a zero W
 * with two of them and a pcpyld. The two scratch registers are really
 * written, hi before lo is read, so they are early-clobber.
 * The zero W is the literal, vu0_load_pair(z, 0): it goes to the constant
 * pool, retail's `lui; addiu; lw 0(r)` of a word in .lit that holds 0.
 * Never give a global's array: that puts the array's ADDRESS in the pool.
 * The bytes of the code are the same, but the word is wrong.
 * A macro, so that the operands are the objects themselves.
 * lo is listed first among the inputs, which decides only the address that
 * GCC makes first: with hi first func_L00_0068E1C0 has 8 words wrong; the
 * other users match with both orders (2026-12-24).
 *
 * US listings (each function name once), pextlw of two words that lw read
 * from memory: 258 sites. At 239, in 86 functions, the three stand in a row
 * with hi first; at 18, in 13 functions, in a row with lo first (not this
 * helper); at one something stands between.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing words, "size" where the length differs:
 *   A func_L00_00617DB0, B func_00493A78, C func_L00_006189D8,
 *   D func_L00_00619770, E func_L00_00618C80
 *                                   A     B     C     D     E
 *   this helper                     0     0     0     0     0
 *   lo loaded first                 4     4     4     4     4
 *   three asms, one each           24    24    20    25    35
 *   words read by C, pextlw asm  size  size  size  size  size
 *   pextlw_asm of vu0_load_x     size  size  size  size  size
 *   an inline taking pointers    size  size  size  size  size
 * func_L00_00617DB0, func_00493A78, func_L00_006189D8,
 * func_L00_00619770, func_L00_00618C80.
 */
#define vu0_load_pair(lo, hi)                                            \
    __extension__({                                                      \
        vu0_q pair_;                                                     \
        s32 hi_, lo_;                                                    \
        __asm__("lw %1, %4\n\tlw %2, %3\n\tpextlw %0, %1, %2"            \
                : "=r"(pair_), "=&r"(hi_), "=&r"(lo_) : "m"(lo), "m#X"(hi)); \
        pair_;                                                           \
    })

/*
 * vu0_store_x(dst, v): the x lane of v straight to a word in memory, `qmfc2
 * r; sw r`. The operand is the vector itself, so that reload makes the
 * qmfc2. The scratch output does nothing, as in vu0_z_float: retail leaves
 * exactly one free register unused at such a store. It is a quadword, as
 * in vu0_read_x: qmfc2 writes 128 bits, and with an s32 func_004327C8 has
 * 5 words wrong.
 *
 * US listings: 72 sites in 52 functions, always the x lane.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only the store changed;
 * differing words, "size" where the length differs, in func_L02_004C7EB0
 * and func_L01_0063B1E8:
 *   this helper                              0     0
 *   no scratch output                       10     9
 *   two scratch outputs                     10    17
 *   qmfc2 and sw in one asm                 11     2
 *   qmfc2 asm to an s32, stored by C        15     3
 *   vu0_read_x, or a cast to s32          size  size
 * func_L02_004C7EB0, func_L01_0063B1E8, func_004327C8.
 */
static __inline__ void vu0_store_x(f32 *dst, vu0_q v) {
    vu0_q a;
    __asm__("sw %2, %0" : "=m"(*dst), "=r"(a) : "r"(v));
}

/*
 * vu0_lane_x(v), vu0_lane_y(v), vu0_lane_z(v): one lane of a vector that is
 * in memory, read by an lwc1 of its own. They are vec_x, vec_y and vec_z for
 * a vector in memory, and like those have one scratch register for y and z
 * and none for x. The scratch does nothing here.
 * The operand is the vector itself, not its address: a local whose address
 * is taken lives in memory all the time, and retail's locals do not (the
 * position in func_L01_004954B8 is loaded into $s0 before it is stored).
 * "m*r": memory, and the * keeps the operand from asking for a general
 * register. If GCC keeps the vector in a register all the same, the text is
 * no address and the assembler stops with an error; use vec_x, vec_y or
 * vec_z there.
 *
 * Why it was not an ordinary C load: GCC fills the delay slot of a call
 * with the instruction before it, but stops its search at an asm. In the
 * US listings (each function name once) 939 calls have an lwc1 in the slot;
 * at 35 calls, in 27 functions, an lwc1 stands right before the jal and the
 * slot is a nop.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only these bodies changed;
 * differing bytes, "size" where the length differs, "error" where it does
 * not assemble:
 *   A func_L01_004B6D28 (x, y, z), B func_L01_004954B8 (x, y),
 *   C func_L01_004B3458 (x, y), D func_00481298 (three z),
 *   E func_L01_004B8EC8 (z)
 *                               A     B     C     D     E
 *   these helpers               0     0     0     0     0
 *   no scratch in y             4     4     6     0     0
 *   no scratch in z             2     0     0  size     8
 *   a scratch in x too          4     0  size     0     0
 *   the address as argument    38  size     0     0     0
 *   operand "m"              size  size  size     -  size
 *   plain C                 error  size  size  size     -
 *   vec_x, vec_y, vec_z      size  size  size     -     -
 * Also exact: func_00414D50, func_L41_00448CA0, func_L01_0046E820,
 * func_L00_006182F8, func_L01_0046FC98, func_L01_004B4290.
 */
static __inline__ f32 vu0_lane_x(vu0_q v) {
    f32 r;
    __asm__("lwc1 %0, %1" : "=f"(r) : "m*r"(v));
    return r;
}

static __inline__ f32 vu0_lane_y(vu0_q v) {
    f32 r;
    s32 a;
    __asm__("lwc1 %0, 4+%2" : "=f"(r), "=&r"(a) : "m*r"(v));
    return r;
}

static __inline__ f32 vu0_lane_z(vu0_q v) {
    f32 r;
    vu0_q a;
    __asm__("lwc1 %0, 8+%2" : "=f"(r), "=&r"(a) : "m*r"(v));
    return r;
}

/* The w lane. Two scratches, as in vu0_pair_floats; no instruction names them.
 * They stand for registers that the original took and left unused.
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing bytes: A func_004746C8, B func_L00_00613828.
 *                                     A     B
 *   this helper                       0     0
 *   the same with "=&r" scratches     0     0
 *   one scratch, s32 or quadword      5     0
 *   no scratch                        5     6
 *   "m" in place of "m*r"          size  size
 * vu0_lane_x, _y and _z stay as they are: 14 of their 30 users change with
 * two scratches. func_005185D0 is exact only with vu0_load_f.
 * The scratches are quadwords: with s32 ones func_0047D850 and func_0047E4C8
 * have 5 words wrong, and the other users do not change.
 * func_004746C8, func_L00_00613828, func_0047D850, func_0047E4C8. */
static __inline__ f32 vu0_lane_w(vu0_q v) {
    f32 r;
    vu0_q a, b;
    __asm__("lwc1 %0, 12+%3" : "=f"(r), "=r"(a), "=r"(b) : "m*r"(v));
    return r;
}

/*
 * vu0_turn_point(v, m, origin): vu0_turn plus a position, v.x * m[0]
 * + v.y * m[1] + v.z * m[2] + origin. One asm per instruction, and acc
 * stands for ACC, as in vu0_turn: no instruction names it and no code comes
 * from it.
 *
 * US listings (each function name once): 167 sites in 79 functions. At 78
 * sites other instructions stand between the four; 89 are adjacent.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing words, "error" where it does not compile (five vectors, more
 * than that file's vf0 to vf4), in func_L02_004C4C00 and
 * func_L01_0052DA08:
 *   this helper                 0     0
 *   one asm of all four     error    30
 *   four asms, no acc          11    28
 *   acc as a float in "f"       0     0
 * func_L02_004C4C00, func_L01_0052DA08.
 */
static __inline__ vu0_q vu0_turn_point(vu0_q v, const vu0_q *m, vu0_q origin) {
    vu0_q r;
    s32 acc;
    __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
    __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
    __asm__("vmaddw.xyzw %0, %2, $vf0w" : "=j"(r) : "l"(acc), "j"(origin));
    return r;
}

/*
 * vu0_z_and_zero(z): the high half (z, 0) of a vector (x, y, z, 0) made of
 * float variables: `daddu rA, $zero, $zero; mfc1 rB, z; pextlw`. It is
 * vu0_pair_floats with a constant zero as the high word. The code is the
 * first alternative, "r". The second one takes a float constant ("F") but is
 * refused ("!"); it is there so that GCC leaves the 0.0f in the operand, and
 * reload loads it as it loads the float. As a plain "r" operand the 0.0f gets
 * a variable of its own, which cse shares and loop.c moves out of a loop.
 * The two scratch outputs are those of vu0_pair_floats, here as early
 * clobbers: with more than one site in a row, reload keeps the zero in a
 * register from site to site, and copies it (`daddu t1, a3, $zero`) where
 * that register is a scratch of the next site. An integer 0 is built again
 * from $zero there.
 * vu0_quad_floats(lo, hi): vu0_pair_floats as a quadword. The allocator
 * ranks a register by its size too.
 * vu0_join(xy, zw): vu0_pack for halves of either size, without the
 * conversion that a parameter would add.
 *
 * US listings (each function name once): 577 sites in 297 functions have a
 * pextlw whose high word is `daddu r, $zero, $zero` and whose low word is an
 * mfc1. None of the 297 was matched before. In func_0043FB38 the site is in
 * a loop, and the zero is loaded again on each pass.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only these bodies changed;
 * differing words, "size" where the length differs, "-" not tested:
 *   A func_00477B90, B func_0043FB38, C func_L02_004C7F30,
 *   D func_004234F8, E func_0041BB08 (z and zero only)
 * (the scratch count and the plain operands with an integer 0, which gives
 * the same code in A to E):
 *                                         A     B     C     D     E
 *   these helpers                         0     0     0     0     0
 *   vu0_pair_floats for x and y           0     8     0     0     -
 *   (z, 0) as a u64                       8     0     0     5     0
 *   both as u64                           0     8     0     0     -
 *   no scratch output, or one, at z       6    28     0     0     3
 *   three                                 2    20     0     0     3
 *   0 as a plain "r"                     19  size    27  size     6
 *   0.0f as a plain "r"                size  size  size  size  size
 * func_L41_00418CE8 has nine sites in three blocks; its differing lines
 * there: this helper 0; integer 0 with early clobbers 2; no early clobbers
 * 30, and 16 bytes too long.
 * Where the function has 0.0f in an FPU register too (a call argument), the
 * disc takes the zero from there: func_L01_00473958, 0 words with 0.0f, 24
 * with an integer 0.
 * func_00477B90, func_0043FB38, func_L02_004C7F30, func_004234F8,
 * func_0041BB08, func_L41_00418CE8, func_L01_00473958.
 */
static __inline__ vu0_q vu0_z_and_zero(f32 z) {
    vu0_q pair;
    s32 a, b;
    __asm__("pextlw %2, %3, %4" : "=&r,&r"(a), "=&r,&r"(b), "=r,r"(pair) : "r,!F"(0.0f), "r,r"(z));
    return pair;
}

static __inline__ vu0_q vu0_quad_floats(f32 lo, f32 hi) {
    vu0_q pair;
    s32 a, b;
    __asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo));
    return pair;
}

#define vu0_join(xy, zw)                                                 \
    __extension__({                                                      \
        vu0_q v_;                                                        \
        __asm__("pcpyld %0, %1, %2" : "=r"(v_) : "r"(zw), "r"(xy));      \
        v_;                                                              \
    })

/*
 * vu0_quat_matrix(m, q): the matrix of the quaternion q, by the VU0
 * microprogram at 0xD28. It takes q in vf15 and leaves the three rows in
 * vf27, vf28 and vf29; row 3 is (0, 0, 0, 1).
 * in stands for vf15 between the vmove and the call, out for the result up
 * to the first store, and the other two stores follow that one. No
 * instruction names these operands. out must not last to the last store: it
 * is in HI, and a mult of the code around would wait for it (3 words).
 *
 * US listings (each function name once): vcallms 0xD28 in 39 functions; the
 * rows are stored from vf27, vf28 and vf29 in 360 places.
 *
 * SN 2.95.3, tested 2026-12-24, func_0043B9C0 with only this body changed;
 * differing words: this helper 0, one asm 13, separate asms without the
 * links 23. Other instructions stand between vmove and vcallms and between
 * the stores there. It is the only function matched with it so far.
 */
static __inline__ void vu0_quat_matrix(vu0_q *m, vu0_q q) {
    s32 in, out;
    __asm__("vmove.xyzw $vf15, %1" : "=h"(in) : "j"(q) : "vf15");
    vu0_store_axis(&m[3]);
    __asm__("vcallms 0xD28\n\tvnop" : "=h"(out) : "h"(in) : "vf27", "vf28", "vf29");
    __asm__("sqc2 $vf28, %0" : "=m"(m[1]) : "h"(out));
    __asm__("sqc2 $vf29, %0" : "=m"(m[2]) : "m"(m[1]));
    __asm__("sqc2 $vf27, %0" : "=m"(m[0]) : "m"(m[1]));
}

/*
 * vu0_load_xy(x, y): two words in memory as the low half of a quadword,
 * `lw x; lw y; pextlw`: vu0_load_pair with its loads the other way round.
 * vu0_load_z(z): the high half (z, 0), `lw z; pextlw r, $zero, z`.
 * Together they build a vector (x, y, z, 0) from three fields; three of the
 * functions below use both. Joined by a pcpyld_asm inside an inline
 * function. x_ and y_ are really written, x before y is read, so they are
 * early-clobber.
 *
 * US listings (each function name once), pextlw of two words that lw read
 * right before it: 257 sites, 239 with the high word first (vu0_load_pair),
 * 18 in 13 functions with the low word first. pextlw of $zero and a word
 * from lw: 21 sites in 16 functions, at all 21 the lw stands right before
 * it and loads another register than the result.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing words, "size" where the length differs, "-" not used there:
 *   A func_L10_003EDC08 (four of each), B func_L05_00462060 (one of
 *   each), C func_004AC7F0 (one vu0_load_xy)
 *                                         A     B     C
 *   these helpers                         0     0     0
 *   xy: y loaded first                    8     2     2
 *   xy: three asms                       88     5    10
 *   xy: vu0_pair of words read by C    size  size  size
 *   xy: pextlw_asm of vu0_load_x       size  size  size
 *   xy: vu0_xy_floats                  size  size  size
 *   z: two asms                        size     9     -
 *   z: z_ early-clobber                   0     0     -
 *   z: pextlw_asm(0, vu0_load_x(z))    size  size     -
 *   z: vu0_z_float                     size  size     -
 *   z: vu0_load_pair(z, 0)             size  size     -
 * func_L10_003EDC08, func_L05_00462060, func_004AC7F0.
 */
#define vu0_load_xy(x, y)                                                \
    __extension__({                                                      \
        vu0_q pair_;                                                     \
        s32 x_, y_;                                                      \
        __asm__("lw %1, %3\n\tlw %2, %4\n\tpextlw %0, %2, %1"            \
                : "=r"(pair_), "=&r"(x_), "=&r"(y_) : "m"(x), "m"(y));   \
        pair_;                                                           \
    })

#define vu0_load_z(z)                                                    \
    __extension__({                                                      \
        vu0_q pair_;                                                     \
        s32 z_;                                                          \
        __asm__("lw %0, %2\n\tpextlw %1, $0, %0"                         \
                : "=r"(z_), "=r"(pair_) : "m"(z));                       \
        pair_;                                                           \
    })

/*
 * vu0_turn_xyz(v, m): v.x * m[0] + v.y * m[1] + v.z * m[2] in xyz, with 1
 * in w. It is vu0_turn for three lanes: `vmove.w` from vf0, then vmulax.xyz,
 * vmadday.xyz, vmaddz.xyz, one asm each. acc stands for ACC, as in vu0_turn:
 * no instruction names it and no code comes from it. "0"(r) says that the
 * last step keeps the w lane.
 *
 * US listings (each function name once): 177 sites of vmulax.xyz,
 * vmadday.xyz, vmaddz.xyz in 72 functions at most. At 111, in 50 functions,
 * other instructions stand between the three; 66 are adjacent. (Whether w
 * comes from vf0 was not counted.)
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing words, "size" where the length differs, "error" where it does
 * not compile (five vectors, that file has vf0 to vf4):
 *   A func_L10_003EDC08 (four sites), B func_L07_0049A6C0 (one)
 *                                  A     B
 *   this helper                    0     0
 *   vmove.w right before vmaddz    0     0
 *   one asm of all four        error    28
 *   four asms, no acc           size    28
 *   acc as s32 in "r"            107     8
 *   acc as f32 in "f"             12     0
 * func_L10_003EDC08, func_L07_0049A6C0.
 */
static __inline__ vu0_q vu0_turn_xyz(vu0_q v, const vu0_q *m) {
    vu0_q r;
    s32 acc;
    __asm__("vmove.w %0, $vf0" : "=j"(r));
    __asm__("vmulax.xyz ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyz ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
    __asm__("vmaddz.xyz %0, %2, %3z" : "=j"(r) : "l"(acc), "j"(m[2]), "j"(v), "0"(r));
    return r;
}

/*
 * vu0_xy_const(x_word, y_word): two constant words as the low half of a
 * quadword, the low word loaded first: `li x; li y; pextlw`. It is
 * vu0_pair_const with its loads the other way round, and vu0_xy_zero for
 * any two words. The result is a quadword, not a doubleword as there: the
 * allocator ranks a register by its size too.
 * vu0_z_const(z_word): vu0_zw_const, the high half (z, 0), as a quadword.
 * Join the two with pcpyld_asm in an inline function of two quadwords
 * (`join` in the files); the macro vu0_join gives another order of loads.
 *
 * US listings (each function name once), pextlw right behind two constant
 * loads: with the low word first 167 sites in 66 functions where at least
 * one word is not 0, and 96 in 70 where both are 0; with the high word first
 * 427 in 218 and 535 in 364.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only these bodies changed;
 * differing words, "size" where the length differs:
 *   A func_L01_00427140, B func_L07_0049A6C0, C func_L10_004D4560
 *                                  A     B     C
 *   these helpers                  0     0     0
 *   high word first                4     3     2
 *   both u64, vu0_pack             6     0     0
 *   only xy as u64                 6     0     0
 *   only z as u64                  0     7     0
 *   joined by vu0_join             0     6     5
 *   x_ and y_ early-clobber        0     0     0
 *   vu0_pair of two constants   size  size  size
 * With pair_ as the first output func_0048C5C0 has 28 words wrong.
 */
#define vu0_xy_const(x_word, y_word)                                     \
    __extension__({                                                      \
        vu0_q pair_;                                                     \
        s32 x_, y_;                                                      \
        __asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %1, %0"            \
                : "=r"(x_), "=r"(y_), "=r"(pair_)                        \
                : "i"(x_word), "i"(y_word));                             \
        pair_;                                                           \
    })

#define vu0_z_const(z_word)                                              \
    __extension__({                                                      \
        vu0_q pair_;                                                     \
        s32 z_;                                                          \
        __asm__("li %1, %2\n\tpextlw %0, $0, %1"                         \
                : "=r"(pair_), "=r"(z_) : "i"(z_word));                  \
        pair_;                                                           \
    })

/*
 * vu0_store_axis3(m): row 3 of a matrix from vf0, addressed from the
 * matrix. With vu0_store_axis(&m[3]) cse writes the address from an older
 * base: 0x50($s0) where the disc has 0x30($a2), the pointer the rows use.
 * US listings (each function name once): sqc2 $vf0, 0x30(register other
 * than $sp) 29 times in 23 functions, 0x30($sp) 68 times in 59.
 * SN 2.95.3, tested 2026-12-24, differing words in func_L00_006F3610: this
 * helper 0, vu0_store_axis 8, "=m" as four floats 8, m + 3 as "r" size.
 * func_L00_006F3610, func_L00_00670478.
 */
static __inline__ void vu0_store_axis3(vu0_q *m) {
    __asm__("sqc2 $vf0, 0x30(%1)" : "=m"(m[3]) : "r"(m));
}

/*
 * vec_w_word(v): the bits of the w lane as an integer, vec_w without its
 * mtc1. US listings (each function name once): 199 pairs of pcpyud and
 * prot3w, 179 go on with mtc1 (vec_w), 20 in 14 functions do not; at all 20
 * the two registers differ. SN 2.95.3, tested 2026-12-24 in
 * func_L00_00610A58, differing bytes: this helper 0, the builtins cast to
 * s64 16, to s32 size.
 * func_L00_00610A58.
 */
static __inline__ s32 vec_w_word(vu0_q v) {
    vu0_q upper;
    s32 bits;
    __asm__("pcpyud %0, %2, %2\n\tprot3w %1, %0" : "=&r"(upper), "=r"(bits) : "r"(v));
    return bits;
}

/*
 * vu0_set_xyz(v, xyz): x, y and z from the second vector, w kept. US
 * listings (each function name once): 347 vmove.xyz.
 * func_L05_004DA3E0, func_L15_004CCA00, func_L01_003DA480.
 */
static __inline__ vu0_q vu0_set_xyz(vu0_q v, vu0_q xyz) {
    __asm__("vmove.xyz %0, %1" : "+j"(v) : "j"(xyz));
    return v;
}

/*
 * vu0_load_f(p): a float of a vector in memory, read by an lwc1 of its own
 * where C's load is scheduled elsewhere. vu0_lane_x to _z take the vector;
 * this takes the float's address, for a w lane or a vector that GCC holds
 * in a register. SN 2.95.3, tested 2026-12-24 in func_005185D0: this helper
 * 0; about 25 plain C forms put the lwc1 before the constant, 4 words.
 * func_005185D0, func_L01_0055AC68.
 */
static __inline__ f32 vu0_load_f(const f32 *p) {
    f32 r;
    __asm__("lwc1 %0, %1" : "=f"(r) : "m"(*p));
    return r;
}

/*
 * vu0_xy_mixed(x, y): one pextlw, the low word loaded first, where one word
 * is a float variable and the other a constant. "F" keeps the constant in
 * the asm until reload, which loads it as a float; as a u32 func_L00_00598200
 * has 94 words wrong. US listings (each function name once), pextlw of one
 * mfc1 and one constant: low float, high lui 28 sites in 19 functions; high
 * float, low lui 20 in 5; high float, low zero 19 in 12.
 * SN 2.95.3, tested 2026-12-24 in func_L00_00598200, differing words: this
 * helper 0, plain "r" size, high word first 19, no scratch 238, one 185,
 * three 93. "m": a float still in memory is loaded by lw (func_0051B168).
 *
 * vu0_z_float_q(z): vu0_z_float with a quadword result, as vu0_z_const is to
 * vu0_zw_const; with the u64 the length differs there.
 *
 * vu0_turn4_acc(v, m, &acc): vu0_turn4 with the caller's ACC variable, as
 * vu0_sum_acc has it, for turns in a row that never mix: with a variable for
 * each GCC overlaps them and saves LO (mflo, mtlo).
 * func_L00_00598200.
 */
#define vu0_xy_mixed(x, y)                                               \
    __extension__({                                                      \
        vu0_q pair_;                                                     \
        s32 a_, b_;                                                      \
        __asm__("pextlw %2, %4, %3"                                      \
                : "=r"(a_), "=r"(b_), "=r"(pair_) : "r#iFm"(x), "r#iFm"(y)); \
        pair_;                                                           \
    })

static __inline__ vu0_q vu0_turn4_acc(vu0_q v, const vu0_q *m, s32 *acc) {
    vu0_q r;
    __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(*acc) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(*acc) : "0"(*acc), "j"(m[1]), "j"(v));
    __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(*acc) : "0"(*acc), "j"(m[2]), "j"(v));
    __asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r) : "l"(*acc), "j"(m[3]), "j"(v));
    return r;
}

static __inline__ vu0_q vu0_z_float_q(f32 z) {
    vu0_q pair;
    s32 a;
    __asm__("pextlw %1, $0, %2" : "=r"(a), "=r"(pair) : "r"(z));
    return pair;
}

/*
 * vu0_resize_xy(v, length): the vector at v scaled to a length on the ground
 * plane; a zero vector stays zero. z and w are kept.
 *
 * It takes the vector by address, because the caller decides which code it
 * makes. `step = vu0_resize_xy(&step, k)`, into the same variable, squares v
 * itself and copies it once; any other result variable, or a vector in
 * memory, gives two copies and the square of the second. By value,
 * func_L01_004674E0 differs in 45 lines.
 *
 * q stands for Q, which vrsqrt writes and vmulq reads. GCC has no name for
 * it, so the operand states the dependency; no instruction names q and no
 * code comes from it. It sits in HI, which nothing around it uses. vmulq
 * writes no Q; its second output has an effect all the same: without it GCC
 * drops one of the two copies.
 *
 * vu0_resize_begin is a macro because its steps must stand on one source
 * line: with @divpad the build puts nops before a vrsqrt that starts a line.
 * squared is the sum of the squares of out.
 *
 * US listings (each function name once): 63 vmulq.xy after a vrsqrt with a
 * length, 61 of them in 46 functions with the vmove in the taken arm.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing lines of the aligned listings (missing and extra ones twice):
 *   A func_0047AB30, B func_L06_004C7220, C func_L01_004674E0 (five uses)
 *                                    A     B     C
 *   this helper                      0     0     0
 *   q in LO, or "=m"(saved[1])       0     0     0
 *   each step on its own line        0     0     4
 *   no second output at vmulq        0     0    38
 *   v by value                       0     0    45
 *   one variable for word and bits   0     2    33
 *   vrsqrt and qmfc2 in one asm      0     6    37
 *   vu0_copy for out = r            28    23    57
 * The three functions above.
 */
#define vu0_resize_begin(v, length, squared, r, out, sum, q)                  \
    {                                                                         \
        vu0_q scale;                                                          \
        s32 word;                                                             \
        r = *(v);                                                             \
        __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));                    \
        __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));                 \
        out = r;                                                              \
        sum = squared;                                                        \
        __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));       \
    }

static __inline__ vu0_q vu0_resize_xy(const vu0_q *v, f32 length) {
    vu0_q out, r, sum;
    vu0_q saved[2];
    s32 bits, q;

    vu0_resize_begin(v, length, vu0_sum_xy(vu0_mul(out, out)), r, out, sum, q);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xy %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r));
    } else {
        __asm__("vsub.xy %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

/*
 * vu0_unit_xy(v): the vector at v made unit length on the ground plane, in
 * place; a zero vector gets zero in x and y. q stands for Q and sits in HI,
 * as in vu0_resize_at. US listings (each function name once): 30 vrsqrt with
 * $vf0w and a two-lane sum, in 19 functions.
 * SN 2.95.3, tested 2026-12-24 in func_L01_00457260 (three uses), differing
 * words: this helper 0, no q input at vmulq size, q as "=m"(saved[1]) size,
 * qmfc2 before the store 9, other orders 16 to 25 or size.
 * func_L01_00457260, func_L01_005011A8.
 */
static __inline__ void vu0_unit_xy(vu0_q *v) {
    vu0_q saved[2];
    vu0_q *unit = v;
    vu0_q sum = vu0_sum_xy(vu0_mul(*v, *v));
    s32 bits, q;

    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        vu0_q r;
        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xy %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
        *unit = r;
    } else {
        vu0_q zero;
        __asm__("vsub.xy %0, $vf0, $vf0" : "=j"(zero));
        saved[1] = zero;
        *v = zero;
    }
}

/* vmove.zw, the twin of vu0_set_w: 18 functions in the US listings.
 * func_L01_00457260. */
static __inline__ vu0_q vu0_set_zw(vu0_q v, vu0_q other) {
    __asm__("vmove.zw %0, %1" : "+j"(v) : "j"(other));
    return v;
}

/*
 * vu0_lit_x(value): the quadword whose x lane is a constant float, by the
 * assembler's li.s (`lui; ori` or `lui`) into the register that qmtc2 reads.
 * It takes the float itself, not its word, and that is what fits retail:
 * GCC takes an asm with a float operand for one that may trap (the mode of
 * the operand is in the asm's own RTL), so loop.c moves it out of a loop
 * only from a place that is reached on every pass before any call. As
 * vu0_const_x(word) it moves from anywhere. A macro, because the operand
 * must stay a constant ("F").
 *
 * US listings (each function name once), a constant loaded for a qmtc2
 * inside a loop: 228 sites in 133 functions come after a branch or a call, and
 * not one of the functions was matched in C before. 13 come first in the loop: 11 of them in
 * loops of 63 instructions and more that have a call, too long for loop.c.
 * func_0047D850 has 1/1024 twice in one loop of 15 instructions: for mul.s
 * it stands before the loop, for the vector inside, after the call.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this constant changed;
 * differing bytes, "size" where the length differs:
 *   A func_004327C8, B func_004300D0, C func_L08_004D04F0
 *                                      A     B     C
 *   this macro                         0     0     0
 *   vu0_const_x(word)               size  size  size
 *   vu0_scalar(word)                size  size  size
 *   vu0_const_x with a second output   0     0  size
 * All 43 users of vu0_const_x match with it too (13 of them do not with
 * the second output), so it can take the place of vu0_const_x.
 * func_004327C8, func_004300D0, func_L08_004D04F0.
 */
#define vu0_lit_x(value)                                       \
    __extension__({                                            \
        vu0_q x_;                                              \
        __asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value))); \
        x_;                                                    \
    })

/*
 * vu0_pair_mixed(lo, hi): one pextlw of a float variable and a constant,
 * the high word loaded first. It is vu0_xy_mixed in the other order, as
 * vu0_pair_floats is to vu0_xy_floats, and vu0_z_and_zero with a constant
 * other than 0. "F" keeps the constant in the asm until reload.
 * US listings (each function name once), pextlw of one mfc1 and one lui
 * constant, both orders: 28 sites in 19 functions (count of func_L00_00598200).
 * SN 2.95.3, tested 2026-12-24 in func_004E8A00, differing words: this
 * helper 0, early-clobber scratches 0, low word first (vu0_xy_mixed) 3, no
 * scratch 11, one 10, three 9, plain "r" (vu0_quad_floats) size.
 * func_004E8A00; a float still in memory ("m"): func_0044DDA0, func_00427088.
 */
#define vu0_pair_mixed(lo, hi)                                           \
    __extension__({                                                      \
        vu0_q pair_;                                                     \
        s32 a_, b_;                                                      \
        __asm__("pextlw %2, %3, %4"                                      \
                : "=r"(a_), "=r"(b_), "=r"(pair_) : "r#iFm"(hi), "r#iFm"(lo)); \
        pair_;                                                           \
    })

/* v turned by three rows, all four lanes; acc is the caller's one variable for ACC, so that the rows never mix. */
#define vu0_turn_row(v, x, y, z, acc)                                                    \
    ({                                                                               \
        vu0_q r_;                                                                    \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v));            \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v)); \
        __asm__("vmaddz.xyzw %0, %2, %3z" : "=j"(r_) : "l"(acc), "j"(z), "j"(v));    \
        r_;                                                                          \
    })

/*
 * vu0_normalize(unit): the vector *unit scaled to length 1 in place; a zero
 * vector stays zero. saved[2] is the helper's own stack, as in vu0_resize_at. q
 * stands for Q and sits in HI, as there; the sum is vu0_sum_acc.
 * It takes the vector's address, because the caller decides whether the
 * address is made before the vector is stored or after: func_005301F8 has
 * both. For a vector by value: { vu0_q r = v; vu0_normalize(&r); return r; }.
 *
 * US listings (each function name once): 924 sites of vrsqrt with vf0.w in
 * 507 functions; 712 in 424 have this whole shape.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing bytes ("size": the length differs):
 *   A func_L01_004954B8, B func_0041D120, C func_004861E8,
 *   D func_L01_0046C778, E func_005301F8 (two sites),
 *   F func_L01_00479D88, G func_L01_0041E5E0
 *                                      A     B     C     D     E     F     G
 *   store, vrsqrt, qmfc2 (this helper) 0     0     0     0     0     0     0
 *   the same, Q as "m"(saved[1])       0     0     0     0     0     0     0
 *   the same, vwaitq to vmulq one asm size size    20    41  size  size  size
 *   qmfc2, vrsqrt, store               6     0     0     6    12    32     8
 *   qmfc2, store, vrsqrt, "r"(bits)   14    12     6     0     0     0     0
 *   vrsqrt, store, qmfc2            size  size     0    35  size  size  size
 * The seven functions above.
 */
static __inline__ void vu0_normalize(vu0_q *unit) {
    vu0_q saved[2], sum;
    s32 bits, acc, q;
    sum = vu0_sum_acc(vu0_mul(*unit, *unit), vu0_ones(), acc);
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        vu0_q r;
        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
        *unit = r;
    } else {
        vu0_q zero;
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        *unit = saved[1] = zero;
    }
}

/*
 * vu0_c60_apart(angle, vf15): vu0_call_c60 with the angle's word and the
 * result in two variables, for the rotations around an axis (vu0_spin,
 * vu0_spin_back). US listings: of 1509 calls whose two transfers were found,
 * 72 in 49 functions have them in two different registers, which one
 * variable cannot give; nearly all of those hold vu0_spin or vu0_spin_back.
 * The result goes straight to vu0_scale_xyz and vu0_sub_y_w, without
 * vu0_from_quad.
 *
 * SN 2.95.3, tested 2026-12-24, differing bytes:
 *                                   func_0041D120   func_004861E8
 *   this helper                               0               0
 *   the result tied to the word          size              size
 *   vu0_call_c60                             60              40
 *
 * The word is a quadword, because GCC weighs a variable by its size when it
 * gives out registers. The same C with only this declaration changed,
 * differing bytes:
 *   A func_L01_0044ACB0, B the eight earlier users
 *                                     A     B
 *   vu0_q word_ (this helper)         0     0
 *   s64 word_                         5
 *   s32 word_                         5     0
 * It cannot replace vu0_call_c60: all 43 users tested differ with it.
 * func_0041D120, func_004861E8, func_L01_0044ACB0.
 */
#define vu0_c60_apart(angle, vf15)                                           \
    __extension__({                                                          \
        vu0_q word_;                                                         \
        vu0_q lanes_;                                                        \
        __asm__("mfc1 %0, %1" : "=r"(word_) : "f"(angle));                   \
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(word_) : "vf15");    \
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15"                         \
                : "=r"(lanes_) : "h"(vf15) : "vf15", "lo");            \
        lanes_;                                                              \
    })

/*
 * vu0_sqrt_slot_into(sum, slot, squares): vu0_sqrt_slot_x with the root
 * written into the register of the squares that were added up; vaddq.x keeps
 * their other lanes. With a new variable GCC gives the root a general
 * register where the next use is vu0_store_x: func_L01_00446AE0 is then
 * 4 bytes short in 22 wordings of the C around it (2026-12-24).
 * Where the sum was made in the register of the squares, squares is the sum.
 * Use: saved[1] = vu0_sqrt_slot_into(sum, saved, squares); return saved[1];
 * SN 2.95.3, tested 2026-12-24: exact at the two sites of func_L01_00446AE0
 * and at two of func_L05_00491560, whose third is vu0_sqrt_slot_x.
 * func_L01_00446AE0, func_L05_00491560.
 */
static __inline__ vu0_q vu0_sqrt_slot_into(vu0_q sum, vu0_q *slot, vu0_q squares) {
    vu0_q root;

    __asm__("vsqrt Q, %0x" : : "j"(sum));
    *slot = sum;
    __asm__("vwaitq" : : );
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "0"(squares));
    return root;
}

/*
 * vu0_quat_between(from, to, rate): the quaternion of a part of the turn from
 * one direction to another: the axis is their cross product, the angle half
 * of minus their dot product times rate, through the microprogram at 0xC60.
 *
 * acc stands for ACC, as in vu0_turn, one variable for the whole helper. The
 * two halves of the cross product stand apart on the disc: the sum and the
 * microprogram come between vopmula and vopmsub and both write ACC, so x of
 * the axis is not the cross product's. That is retail's own order: GCC gives
 * it only if vopmsub stands behind the call in the source and the call names
 * ACC as written.
 *
 * US listings (each function name once): vopmula, vadday, vmaddz, vcallms
 * 0xC60, vopmsub in this order at 4 sites, all open: func_004EA8D0,
 * func_00422320, func_L01_00433FF0, func_L01_00481868. The last three have
 * no neg.s, read the lanes as floats (prot3w) and set W by vmove.w: the same
 * order, another end, not tested.
 *
 * SN 2.95.3, tested 2026-12-24, func_004EA8D0, differing words, "size" where
 * the length differs:
 *   this helper                                          0
 *   a whole cross product before or after the sum       46 or more
 *   ACC as the caller's quadword in memory              17
 *   vopmsub behind the call, but the call without acc   45
 *   acc only written, not read, by vadday             size
 */
static __inline__ vu0_q vu0_quat_between(vu0_q from, vu0_q to, f32 rate) {
    vu0_q saved[1];
    vu0_q product, ones, sum, word, lanes, axis;
    s32 vf15, acc;
    f32 angle;

    product = vu0_mul(from, to);
    __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(to), "j"(from));
    ones = vu0_ones();
    __asm__("vadday.x ACC, %1, %1y" : "+l"(acc) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(ones), "j"(product), "l"(acc));
    saved[0] = sum;
    angle = -vu0_read_x(sum) * 0.5f * rate;
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(angle * 0.5f));
    __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(word) : "vf15");
    __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(word), "+l"(acc) : "h"(vf15) : "vf15");
    __asm__("vopmsub.xyz %0, %0, %2" : "+j"(from), "+l"(acc) : "j"(to));
    lanes = vu0_from_quad(word);
    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(axis) : "j"(from), "j"(lanes));
    __asm__("vsuby.w %0, %1, %2y" : "+j"(axis) : "j"(vu0_clear()), "j"(lanes));
    return axis;
}

/*
 * vu0_sqrt_held_x(v, slot): the root of x with v stored to slot while Q is
 * computed; vsqrt names Q in HI, so it may move among the stores around it.
 * US listings: 17 sites in 15 functions have stores between vsqrt and the
 * slot's store, which vu0_sqrt_slot_x cannot give (and five of its users
 * get another length with this one). SN 2.95.3, tested 2026-12-24:
 * vu0_sqrt_open_x leaves 6 words in func_0047F8A0.
 * func_L01_004B95F8, func_0047F8A0, func_L41_00418CE8.
 */
static __inline__ vu0_q vu0_sqrt_held_x(vu0_q v, vu0_q *slot) {
    vu0_q root;
    s32 q;
    __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(v));
    *slot = v;
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "h"(q));
    return root;
}

/*
 * vu0_sqrt_fence_x(sum, slot): vu0_sqrt_held_x whose vwaitq reads Q too. An
 * asm with an input and no output empties cse's table, so an address used
 * before and after the length is built twice, as on the disc. SN 2.95.3,
 * tested 2026-12-24, differing words: func_L41_00412A88 this helper 0,
 * vu0_sqrt_slot_x 5, vu0_sqrt_held_x size. func_L01_004B95F8 and
 * func_L41_00418CE8 are exact with both, func_0047F8A0 only with held_x.
 */
static __inline__ vu0_q vu0_sqrt_fence_x(vu0_q sum, vu0_q *slot) {
    vu0_q root;
    s32 q;

    __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum));
    *slot = sum;
    __asm__("vwaitq" : : "h"(q));
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "h"(q));
    return root;
}

/*
 * vu0_resize_copy_xy(v, length): vu0_resize_copy on the ground plane; a zero
 * vector stays zero, z and w are kept. The vector goes in by value, and vmulq
 * has no output for Q: GCC then multiplies the caller's own register, and the
 * vector is copied once.
 *
 * US listings (each function name once), vmulq.xy after a vrsqrt with a
 * length: 8 sites in 8 functions square one copy of a vector that was
 * computed just before (this helper); 8 have two copies and 18 square the
 * vector itself (vu0_resize_xy); at 26 the vector comes from memory.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing words, "size" where the length differs:
 *   A func_L01_005011A8, B func_L01_0043B020
 *                                    A     B
 *   this helper                      0     3
 *   v by address                  size  size
 *   second output at vmulq        size  size
 *   r = v before the mfc1            7     3
 *   one variable for word and bits   0    20
 *   vrsqrt and qmfc2 in one asm      0  size
 *   vu0_resize_xy (by address)    size  size
 * Exact: func_L01_005011A8. func_L01_0043B020 and its twins func_L01_004920D0
 * and func_L01_004C1A58 have the same shape and are three registers short.
 */
#define vu0_resize_copy_begin(v, length, squared, r, sum, q)                  \
    {                                                                         \
        vu0_q scale;                                                          \
        s32 word;                                                             \
        __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));                    \
        __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));                 \
        r = v;                                                                \
        sum = squared;                                                        \
        __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));       \
    }

static __inline__ vu0_q vu0_resize_copy_xy(vu0_q v, f32 length) {
    vu0_q r, sum;
    vu0_q saved[2];
    s32 bits, q;

    vu0_resize_copy_begin(v, length, vu0_sum_xy(vu0_square(r)), r, sum, q);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xy %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xy %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/*
 * vu0_resize_at(v, length): the vector at v scaled to a length; a zero vector
 * stays zero. The game's library helper, inlined in thousands of places
 * (5,267 functions of the image have its vrsqrt). saved[2] is the helper's
 * own stack: retail reserves 0x20 bytes at every site, stores the squared
 * length in the first quadword and never touches the second.
 *
 * It takes the vector by address, like vu0_resize_xy, because the caller
 * decides which code it makes. `step = vu0_resize_at(&step, k)`, into the same
 * variable, squares v itself and copies it once (336 sites in the US
 * listings, each function name once). Any other result variable, or a
 * vector in memory, gives two copies and the square of the second (885).
 *
 * q stands for Q and the second output of vmulq keeps the two copies, as in
 * vu0_resize_xy. The sum is an inline of its own, so that it does not stand
 * on vu0_resize_begin's source line (@divpad).
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing lines of the aligned listings (missing and extra ones twice):
 *   A func_00423218, B func_L00_005684C0, C func_L01_00495398 (two copies),
 *   D func_00475988, E func_L01_004D8FA8, F func_L41_0043AC98,
 *   G func_L01_004FDAA0 (one copy)
 *                                    A     B     C     D     E     F     G
 *   this helper                      0     0     0     0     0     0     0
 *   q in LO                          0     0     0     0     0     0     0
 *   q as "=m"(saved[1])              0     0     0     4     0     0     0
 *   vu0_sum_slot_xyz                 0     0     0    12     0     0     0
 *   each step on its own line        0     0     0     4     4     0     2
 *   one variable for word and bits   0     0     0     0     0     9     0
 *   v by value                      12    10    49     0     0     0     0
 *   no second output at vmulq        0     0     0    72     4     6    45
 *   vrsqrt and qmfc2 in one asm      6     4     6     6     0     9     8
 *   vu0_copy for out = r            17    17    14    33    29    28    39
 * With a clobber of HI instead of the second output func_L01_0041EB38 has 9
 * words wrong. func_L01_00559CD8 and func_0047ADF0 are exact only with this
 * helper. With vu0_square(out) for vu0_mul(out, out) func_L04_00404F18 is 8
 * bytes short: the disc loads a vector from its stack slot once per operand.
 *
 * vu0_resize_by(v, length, weight): the same with the vector of ones given by
 * the caller. The disc of three functions builds the ones at the top, in front
 * of the first call, and reads them from the stack after a loop; vu0_resize_at
 * has its vmaxw behind that call. func_004252C0, func_L01_00438CE8 and
 * func_L00_00582E50 (one routine in three programs), differing bytes in each:
 *   vu0_resize_by, vu0_q ones = vu0_ones() as a local     0
 *   vu0_resize_at                                        60
 *   the same steps in the file without q               size (vrsqrt is dropped)
 *   vrsqrt without outputs, no q                      21 to 65, or size
 */
static __inline__ vu0_q vu0_resize_by(const vu0_q *v, f32 length, vu0_q weight) {
    vu0_q out, r, sum;
    vu0_q saved[2];
    s32 bits, q;

    vu0_resize_begin(v, length, vu0_sum_lo_xyz(vu0_mul(out, out), weight), r, out, sum, q);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

static __inline__ vu0_q vu0_resize_at(const vu0_q *v, f32 length) {
    return vu0_resize_by(v, length, vu0_ones());
}

/*
 * vu0_resize_at_slot(v, length): vu0_resize_at with ACC of the sum in the
 * slot saved[1], as in vu0_sum_slot_xyz. vadday is then a store for the
 * scheduler and stays behind the loads that make the length, here a dot
 * product of the vector itself. In LO nothing holds it back. vmulq clobbers
 * HI, where q sits: that keeps the two copies like the second output of
 * vu0_resize_at, but counts r only once.
 *
 * US listings (each function name once): 392 sites of a vrsqrt with a length
 * square the vector itself and copy it; at 262 of them, in 183 functions, the
 * vector, the copy and the result have a register each, as here.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing words, "size" where the length differs:
 *   A func_L01_005A5A08, B func_L01_004FDAA0, C func_L00_0060D348,
 *   D func_L41_004443E8, E func_L01_00483D28, F func_00475988
 *                                    A     B     C     D     E     F
 *   this helper                      0     0     0     2    20     2
 *   vu0_resize_at                 size     0     0     0     0     0
 *   the clobber on LO                0     0     0     2    20     2
 *   "=h"(q) at vmulq, no clobber    11     0     0     2    20     2
 *   neither                       size  size     0     2  size  size
 * D to F show that vu0_resize_at stays right for other places.
 * func_L01_005A5A08.
 */
static __inline__ vu0_q vu0_resize_at_slot(const vu0_q *v, f32 length) {
    vu0_q out, r, sum, weight;
    vu0_q saved[2];
    s32 bits, q;

    weight = vu0_ones();
    vu0_resize_begin(v, length, vu0_sum_slot_xyz(vu0_square(out), weight, &saved[1]), r, out, sum, q);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r) : "hi");
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

/*
 * vu0_add_apart_xyz(a, b), vu0_sub_apart_xyz(a, b), vu0_scale_apart_xyz(v,
 * scale): vu0_add_xyz, vu0_sub_xyz and vu0_scale_xyz whose result is a
 * variable of its own. It is tied to the first operand, so the instruction
 * is the same; GCC has one copy less before its first pass. The number of
 * instructions there sizes the hash table of the global pass, and the table's
 * order gives the stack slots of the values kept over calls: with the plain
 * three func_L01_005A5A08 has 1058 instructions, with these 1022, and its
 * slots need 1020 to 1023.
 *
 * SN 2.95.3, tested 2026-12-24, all 401 functions in src/ that use the plain
 * three, one of them changed to its form here; not exact any more:
 *   add     func_L00_005D4570 (5 words), func_L01_0046CCF0, func_00428608
 *           (both size)
 *   sub     func_L41_00412288 (size)
 *   scale   func_L00_00619908 (13 words), func_L01_0052DA08 (size)
 * No single form serves all of them.
 * func_L01_005A5A08.
 */
static __inline__ vu0_q vu0_add_apart_xyz(vu0_q a, vu0_q b) {
    vu0_q r;
    __asm__("vadd.xyz %0, %0, %1" : "=j"(r) : "j"(b), "0"(a));
    return r;
}

static __inline__ vu0_q vu0_sub_apart_xyz(vu0_q a, vu0_q b) {
    vu0_q r;
    __asm__("vsub.xyz %0, %0, %1" : "=j"(r) : "j"(b), "0"(a));
    return r;
}

static __inline__ vu0_q vu0_scale_apart_xyz(vu0_q v, vu0_q scale) {
    vu0_q r;
    __asm__("vmulx.xyz %0, %0, %1x" : "=j"(r) : "j"(scale), "0"(v));
    return r;
}

/*
 * vu0_low_pair(hi, lo): pextlw on quadwords, the x and y lanes of both,
 * interleaved: lo.x, hi.x, lo.y, hi.y. hi may be a constant 0. lo is the
 * asm's first input: GCC ties the result to the first input that dies, so
 * the order decides registers. The compiler's __builtin_pextlw gives others:
 * 26 and 36 differing words in func_0047AA40 and func_L00_005EAA08.
 *
 * SN 2.95.3, tested 2026-12-24; first input of pextlw, pextuw and the
 * pcpyld in a transpose, differing bytes, "size" where the length differs:
 *   A func_00493668, B func_L07_0049A758, C func_L14_003E9560,
 *   D func_0047AA40, E func_L00_005EAA08
 *                       A     B     C     D     E
 *   lo, lo, lo          0     0     0     0     0
 *   hi, lo, lo          0     0     0     0     0
 *   any, lo, hi         0  size    32     0     0
 *   any, hi, lo        41     0     0     0     0
 *   hi, hi, hi         41  size    32     0     0
 */
static __inline__ vu0_q vu0_low_pair(vu0_q hi, vu0_q lo) {
    vu0_q r;
    __asm__("pextlw %0, %z2, %1" : "=r"(r) : "r"(lo), "rJ"(hi));
    return r;
}

/* vu0_high_pair(hi, lo): pextuw, the same for the z and w lanes. */
static __inline__ vu0_q vu0_high_pair(vu0_q hi, vu0_q lo) {
    vu0_q r;
    __asm__("pextuw %0, %z2, %1" : "=r"(r) : "r"(lo), "rJ"(hi));
    return r;
}

/* vu0_upper_pair(hi, lo): pcpyud, the upper halves of both: lo.z, lo.w, hi.z, hi.w. */
static __inline__ vu0_q vu0_upper_pair(vu0_q hi, vu0_q lo) {
    vu0_q r;
    __asm__("pcpyud %0, %2, %1" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}

/* vu0_lower_pair(hi, lo): pcpyld, the lower halves of both. pcpyld_asm is the same with hi as its first input. */
static __inline__ vu0_q vu0_lower_pair(vu0_q hi, vu0_q lo) {
    vu0_q r;
    __asm__("pcpyld %0, %2, %1" : "=r"(r) : "r"(lo), "r"(hi));
    return r;
}

/*
 * vu0_transpose(out, in): rows into columns; out may be in. About 60 retail
 * functions hold this pextlw, pextuw, pcpyld, pcpyud group. func_0047AA40 and
 * func_L00_005EAA08 are exact with it.
 */
static __inline__ void vu0_transpose(vu0_q *out, const vu0_q *in) {
    vu0_q a = in[0], b = in[1], c = in[2], d = in[3];
    vu0_q ab, cd, ab2, cd2;

    cd = vu0_low_pair(d, c);
    ab = vu0_low_pair(b, a);
    cd2 = vu0_high_pair(d, c);
    ab2 = vu0_high_pair(b, a);
    out[0] = vu0_lower_pair(cd, ab);
    out[1] = vu0_upper_pair(cd, ab);
    out[2] = vu0_lower_pair(cd2, ab2);
    out[3] = vu0_upper_pair(cd2, ab2);
}

/*
 * vu0_set_xy(v, xy) and vu0_copy_z(v, z): v with its x and y lanes, or its z
 * lane, taken from another vector by `vmove.xy` / `vmove.z`; the partners of
 * vu0_set_xyz, vu0_set_zw and vu0_set_w. (vu0_set_z takes its value from the
 * x lane of a register instead, by vaddx.z.) GCC has no instruction that
 * writes some lanes of a vector register.
 *
 * US listings (each function name once): vmove.xy at 60 sites in 43
 * functions, vmove.z at 33 sites in 26 (vmove.w 936, vmove.xyz 411, .zw 28).
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only the two bodies changed:
 *   A func_L01_004261B8, B func_L01_003D3FD8 (disc 620 bytes)
 *                                              A     B
 *   these helpers                              0     0
 *   "=j"(r) with "0"(v)                        0     0
 *   vmove as a volatile asm                   42    42
 *   z through vec_z and vaddx.z              640   640 bytes
 *   z through vu0_lane_z and vaddx.z         632   632 bytes
 *   xy by pcpyud and pcpyld in C             628   628 bytes
 *   xy from memory, lqc2 inside the asm      636   636 bytes
 *   lanes as floats through a pointer        compiler error
 */
static __inline__ vu0_q vu0_set_xy(vu0_q v, vu0_q xy) {
    __asm__("vmove.xy %0, %1" : "+j"(v) : "j"(xy));
    return v;
}

static __inline__ vu0_q vu0_copy_z(vu0_q v, vu0_q z) {
    __asm__("vmove.z %0, %1" : "+j"(v) : "j"(z));
    return v;
}

/*
 * vu0_sub_x_xyz(v, x): the x lane of x taken from x, y and z of v
 * (`vsubx.xyz`), all three at once; vu0_sub_z is the same for z alone.
 *
 * US listings (each function name once): vsubx.xyz at 47 sites in 22
 * functions, vaddx.xyz at 41 sites.
 *
 * SN 2.95.3, func_L01_0047AEC8 (632 bytes), tested 2026-12-24, the same C
 * with only this step changed:
 *   this helper                                      0
 *   "=j"(r) : "j"(v), "j"(x)                        45 bytes differ
 *   volatile asm                                    74 bytes differ
 *   vsub.xyz with a quadword of three constants    652 bytes
 *   vsub.xyz with vu0_scale(vu0_ones(), x)         648 bytes
 */
static __inline__ vu0_q vu0_sub_x_xyz(vu0_q v, vu0_q x) {
    __asm__("vsubx.xyz %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/*
 * vu0_sub_xy(v, w) / vu0_add_xy(v, w): x and y of w taken from, or added to,
 * those of v, whose z and w stay (`vsub.xy`, `vadd.xy`).
 *
 * US listings (each function name once): vsub.xy of two vectors at 96 sites
 * (89 more start from vf0 and clear the lanes), vadd.xy at 54 sites in 37
 * functions. func_00431EF8, func_L02_004CAB78, func_L01_004F0A70 and
 * func_00522438 have their own copy of vu0_add_xy.
 *
 * SN 2.95.3, func_L05_00466058 (576 bytes), tested 2026-12-24, the same C
 * with only this body changed:
 *   this helper                                    0
 *   volatile asm                                 572 bytes
 *   "=j"(r) : "j"(v), "j"(w)                     584 bytes
 *   vsub.xyz and vmove.zw back                   600 bytes
 *   lanes as floats                              636 bytes
 */
static __inline__ vu0_q vu0_sub_xy(vu0_q v, vu0_q w) {
    __asm__("vsub.xy %0, %0, %1" : "+j"(v) : "j"(w));
    return v;
}

static __inline__ vu0_q vu0_add_xy(vu0_q v, vu0_q w) {
    __asm__("vadd.xy %0, %0, %1" : "+j"(v) : "j"(w));
    return v;
}

/*
 * One lane changed by the x lane of another register, the lanes and steps
 * that vu0_add_x/_y/_z and vu0_sub_z do not have.
 *
 * US listings (each function name once): vaddx.w at 27 sites in 22
 * functions, vsubx.w at 40 in 24, vmulx.z at 27 in 16, vminix.w at one
 * (vminix.x, .y and .z at 67). GCC has no instruction for one lane.
 *
 * SN 2.95.3, func_L01_004AB360 (1404 bytes), tested 2026-12-24, the same C
 * with only these bodies changed:
 *   these helpers                                       0
 *   "=j"(r) : "j"(v), "j"(x)                         1396 bytes
 *   volatile asm                                       19 bytes differ
 *   minimum by vec_w, a float test and vmove.w       1452 bytes
 *   z negated by vec_z, neg.s and vu0_set_z          1412 bytes
 */
static __inline__ vu0_q vu0_add_w(vu0_q v, vu0_q x) {
    __asm__("vaddx.w %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q vu0_sub_w(vu0_q v, vu0_q x) {
    __asm__("vsubx.w %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q vu0_min_w(vu0_q v, vu0_q x) {
    __asm__("vminix.w %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q vu0_scale_z(vu0_q v, vu0_q x) {
    __asm__("vmulx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/*
 * vu0_sqrt(sum, saved): the square root of sum's x lane. saved is the
 * caller's own vu0_q[2], normally of an inline length helper: the sum goes
 * to saved[0] and the root to saved[1], so the caller stores neither. One
 * body for vu0_sqrt_slot_x, _open_x, _held_x and _fence_x.
 *
 * q stands for Q and sits in HI: no instruction names it. vsqrt then has an
 * output, so it is no barrier and other stores can pass it. vwaitq has none,
 * so it is one, and GCC forgets known values at it, as retail's code does.
 *
 * All five statements stand on one source line because of @divpad: the build
 * puts two nops before a vsqrt that starts a source line and one if it is
 * the second instruction of the line. US listings (each function name once),
 * nops before vsqrt: two at 1228 of 1273 sites. 14 sites in 12 functions
 * have one nop, and there the store of an earlier root stands before it (two
 * lengths in a row): that store and vsqrt share a line. The other 31 sites
 * have another shape (func_00470BF0, the collision functions).
 *
 * US listings, what stands between the instructions: vsqrt and vwaitq have
 * the store of the sum alone between them at 1150 sites and other
 * instructions too at 86; at 257 of these 1236 vwaitq and vaddq are apart.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing bytes, "size" where the length differs:
 *   A func_L01_00479D88, B func_L10_004D5498, C func_L01_004FDDC0,
 *   D func_L01_004B95F8, E func_L01_00460408, F func_L01_005D4C40,
 *   G func_L00_005D4570, H func_L41_00412A88, I func_L00_006C81E0
 *                                    A     B     C     D     E     F     G     H     I
 *   this helper                      0     0     0     0     0     0     0     0     0
 *   each statement on its own line size    0     0     0     0     0     0     0     0
 *   the root's store on its own    size    0     0     0     0     0     0     0     0
 *   vwaitq without q                 0    11     0     0     0     0     0     0     0
 *   the sum's store after vsqrt   size     0    24     0  size  size  size     0  size
 *   vsqrt without an output       size    36    34  size  size  size  size  size  size
 *   Q in LO                          0     0     0     0     0     0     0     0     0
 *   Q as "=m"(saved[1])           size  size     0    26     0     0     0     0     0
 */
static __inline__ vu0_q vu0_sqrt(vu0_q sum, vu0_q *saved) {
    vu0_q root;
    s32 q;
    saved[0] = sum; __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); __asm__("vwaitq" : : "h"(q)); __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "h"(q)); saved[1] = root;
    return root;
}

/*
 * vu0_sqrt_into(sum, saved, squares): vu0_sqrt with the root written into
 * the register of the squares that were added up; vaddq.x keeps their other
 * lanes. Where the sum was made in that register, squares is the sum.
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing bytes:
 *   A func_L05_00491560 (two of its three roots), B func_L01_00446AE0,
 *   C func_L01_004289F0
 *                                    A     B     C
 *   this helper                      0     0     0
 *   vwaitq with q as an input     size     0     0
 *   the sum's store after vsqrt      0     0     0
 *   vu0_sqrt                        18  size    10
 */
static __inline__ vu0_q vu0_sqrt_into(vu0_q sum, vu0_q *saved, vu0_q squares) {
    vu0_q root;
    s32 q;
    saved[0] = sum; __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); __asm__("vwaitq" : : ); __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "0"(squares), "h"(q)); saved[1] = root;
    return root;
}

/*
 * vu0_cross_acc(old, a, b, acc): vu0_cross_xyz with the caller's ACC
 * variable, the one its vu0_sum_acc uses, so that a dot product and a cross
 * product in one block never mix. With a variable for each, GCC starts the
 * cross product before the sum of the dot product. A macro for the same
 * reason as vu0_sum_acc.
 *
 * US listings (each function name once): 740 cross products; at 19, in 15
 * functions (frontbin copies left out), the sum (vmaddz.x) of a dot product
 * stands right before vopmula with no branch between.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only the cross product and
 * the sum before it changed; differing bytes in func_L01_00652B40:
 *   this helper with vu0_sum_acc         0
 *   vu0_cross_xyz with vu0_sum_acc      62
 *   vu0_cross_xyz, vu0_sum_slot_xyz     70
 *   vu0_cross_xyz, vu0_sum_xyz        size
 * func_L01_00652B40.
 */
#define vu0_cross_acc(old, a, b, acc)                                        \
    __extension__({                                                          \
        vu0_q r_ = (old), a_ = (a), b_ = (b);                                \
        __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a_), "j"(b_));   \
        __asm__("vopmsub.xyz %0, %2, %3"                                     \
                : "+j"(r_) : "l"(acc), "j"(b_), "j"(a_));                    \
        r_;                                                                  \
    })

/*
 * vu0_transpose3(out, in): three rows into columns, with 0 as the fourth row
 * (`pextlw rA, $zero, rC`, `pextuw rA, $zero, rC`); out may be in. This is how
 * the game turns a vector back into an object's own axes.
 *
 * Seven asms that write the row variables themselves. With the pair helpers
 * the results are pseudos of their own, and func_L01_00433478, where a, b and
 * c are kept across the whole block, is 8 bytes too long.
 *
 * US listings (each function name once): pextuw with a second operand 91
 * times in 50 functions and with $zero, not followed by mtc1, 29 times in 17;
 * 13 open functions hold this three-row group, about 30 the four-row one.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing bytes, "size" where the length differs:
 *   A func_L01_00433478, B func_L07_0049A758, C func_L14_003E9560
 *                                   A     B     C
 *   this helper                     0     0     0
 *   vu0_low_pair and so on       size     0     0
 *   pcpyud with lo first            0  size  size
 *   pcpyld with hi first            0  size    32
 *   pextlw, pextuw with hi first    0     0     0
 * func_L01_00433478, func_L07_0049A758, func_L14_003E9560.
 * The same shape with four rows is exact in all five users of vu0_transpose.
 */
static __inline__ void vu0_transpose3(vu0_q *out, const vu0_q *in) {
    vu0_q a = in[0], b = in[1], c = in[2];
    vu0_q cd, cd2, ab, ab2;

    __asm__("pextlw %0, $0, %1" : "=r"(cd) : "r"(c));
    __asm__("pextuw %0, $0, %1" : "=r"(cd2) : "r"(c));
    __asm__("pextlw %0, %2, %1" : "=r"(ab) : "r"(a), "r"(b));
    __asm__("pextuw %0, %2, %1" : "=r"(ab2) : "r"(a), "r"(b));
    __asm__("pcpyld %0, %2, %1" : "=r"(a) : "r"(ab), "r"(cd));
    __asm__("pcpyud %0, %2, %1" : "=r"(b) : "r"(cd), "r"(ab));
    __asm__("pcpyld %0, %2, %1" : "=r"(c) : "r"(ab2), "r"(cd2));
    out[0] = a;
    out[1] = b;
    out[2] = c;
}

/*
 * vu0_zero_q(): a quadword zero in a general register, `por rA, $zero, $zero`, for a zero that several stores share.
 * A plain `m[0] = m[1] = 0` gives the same instruction, but only at reload: GCC puts the constant into each store
 * (movti takes 0), so the first scheduler sees stores of a constant (unit alu, two in a cycle) and not stores of a
 * register (unit memory, one in a cycle). Everything near them comes out in another order.
 *
 * US listings (each function name once): `por rA, $zero, $zero` 287 times in 208 functions; in 13 functions at least
 * two stores share it. func_00493668, func_0044B800, func_L00_005CFDA0, func_L05_00465258, func_005256E0 and
 * func_L00_00603358 were open; func_L00_006F17F0, func_L01_004891A8, func_L01_003D3FD8 and func_L01_004261B8 match with a plain 0.
 *
 * SN 2.95.3, func_00493668 (440 bytes), tested 2026-12-24, the same C with only the zero changed:
 *   this helper                                          0
 *   plain 0, chained, in four statements, a local,
 *   an inline that takes the zero or the pointer     16 bytes differ
 *   pcpyld_asm(0, 0)                                  2 bytes (another instruction)
 *   __builtin_por, pxor, pcpyld, pextlw of (0, 0)      444 bytes
 *   {0} as initializer                               88 bytes differ
 *   memset                                           448 bytes
 *   the store in the asm, "=m"(*p) : "r"(0)          127 bytes differ
 * func_L00_00603358 (192 bytes): this helper 0, plain 0 in the same C 9 bytes differ.
 * func_00493668, func_L00_00603358.
 */
static __inline__ vu0_q vu0_zero_q(void) {
    vu0_q r;
    __asm__("por %0, $0, $0" : "=r"(r));
    return r;
}

/*
 * fmin_asm(a, b), fmax_asm(a, b): a bare min.s and max.s, the twins of fabs_asm; rac3-decomp has both.
 * SN cc1 emits the two itself from `a < b ? a : b` under -ffast-math, and then fills delay slots with them. Most of
 * the US disc's 1566 sites (514 functions, 195 in a delay slot) are that and keep the C form. These helpers are for a
 * pair behind a `continue` test whose bc1tl has its own copy of the loop's step: the delay slot pass stops looking at
 * an asm, not at an instruction of its own.
 *
 * SN 2.95.3, tested 2026-12-24, func_L00_006B1C60 (3300 bytes), the same C with only the pair changed:
 *   this helper                                             0 bytes differ
 *   ?: under -ffast-math, 6 wordings                     3292 or 3324 bytes
 *   this helper everywhere, without -ffast-math          3316 bytes
 * func_L00_006B1C60; in rac3-decomp its counterpart func_L01_004E48C8.
 */
static __inline__ f32 fmin_asm(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static __inline__ f32 fmax_asm(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/*
 * vu0_to_quad(v): a vector register as a quadword in a general register,
 * `qmfc2 r, vf`, the other way round from vu0_from_quad. For a result that
 * the function keeps in $s0 to $s7 over a call and stores with sq. In plain C
 * gcse replaces the kept variable by the result of the asm, a vector
 * register, and it lives in a stack slot instead.
 *
 * US listings (each function name once, frontbin left out): 97 qmfc2 whose
 * register is stored by an sq a few instructions later, in 83 functions; in
 * 5 of them the register is a saved one (func_0046B6D8, func_00515AF0,
 * func_L01_004AFE70, func_L01_004B1480, func_L15_004DEF50).
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this step changed;
 * differing bytes in func_L01_004AFE70 (504 bytes):
 *   this helper                              0
 *   position = the vector, in C            370
 *   the same with -fno-gcse               size
 * func_L01_004AFE70.
 */
static __inline__ vu0_q vu0_to_quad(vu0_q v) {
    vu0_q raw;
    __asm__("qmfc2.ni %0, %1" : "=r"(raw) : "j"(v));
    return raw;
}

/*
 * vu0_turn_open(v, m): vu0_turn as the game's library has it, with the last
 * write of ACC as an asm without an output. Such an asm is volatile for GCC
 * and stays when nobody reads the result; vmaddw has one and goes away.
 *
 * US listings (each function name once): a turn whose vmaddw is missing, the
 * three ACC steps in place, ends func_L01_00470528 and func_L05_004DF018 and
 * stands before another turn in func_L01_004D5A30 and func_L05_004DDA28.
 * With vu0_turn GCC deletes all four instructions.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing bytes in func_L01_00470528, "size" where the length differs:
 *   this helper                              0
 *   all three steps without an output        6
 *   all three volatile, acc handed on        6
 *   vu0_turn                              size
 */
static __inline__ vu0_q vu0_turn_open(vu0_q v, const vu0_q *m) {
    vu0_q r;
    s32 acc;
    __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
    __asm__("vmaddaz.xyzw ACC, %1, %2z" : : "l"(acc), "j"(m[2]), "j"(v));
    __asm__("vmaddw.xyzw %0, $vf0, %1w" : "=j"(r) : "j"(v));
    return r;
}

/*
 * vu0_quat_rows(rows, q, state, acc): the matrix of the quaternion q by the
 * VU0 program at 0xD28, stored to rows and left in vf27, vf28 and vf29.
 * vu0_quat_turn_row(v, state, acc): v turned by the three rows while they
 * are still in those registers.
 * state stands for vf27 to vf29 and sits in HI, acc stands for ACC and sits in
 * LO; no instruction names them. acc is one variable of the function. The
 * second and third store name the row before as an input: only its order is
 * meant, as in vu0_quat_matrix.
 *
 * US listings (each function name once): the rows stored from vf27, vf28 and
 * vf29 and multiplied from those registers in the same place in 15 functions.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing words:
 *   A func_0047AF98, B func_L01_004C8CC8, C func_0043E918
 *                                                    A     B     C
 *   this helper                                      0     0    41
 *   the stores without the row before                0     0    41
 *   state only at the first store                    0     0    41
 *   vmove and vcallms as one asm without outputs     0    23    48
 *   "memory" at the three stores (not allowed)       0     0     0
 * func_0047AF98, func_L01_004C8CC8. Not func_0043E918, func_0043EA08,
 * func_L00_005A1188 and func_L00_005A1278: they load two rows of the matrix
 * again after the stores, and GCC knows that a store to the stack cannot
 * change what a parameter points to.
 */
#define vu0_quat_rows(rows, q, state, acc)                                                         \
    {                                                                                              \
        s32 in_;                                                                                   \
        __asm__("vmove.xyzw $vf15, %1" : "=h"(in_) : "j"(q) : "vf15");                             \
        __asm__("vcallms 0xD28\n\tvnop"                                                            \
                : "=h"(state), "=l"(acc) : "0"(in_) : "vf27", "vf28", "vf29");                     \
        __asm__("sqc2 $vf27, %0" : "=m"((rows)[0]) : "h"(state));                                  \
        __asm__("sqc2 $vf28, %0" : "=m"((rows)[1]) : "h"(state), "m"((rows)[0]));                  \
        __asm__("sqc2 $vf29, %0" : "=m"((rows)[2]) : "h"(state), "m"((rows)[1]));                  \
    }

#define vu0_quat_turn_row(v, state, acc)                                                           \
    __extension__({                                                                                \
        vu0_q r_, v_ = (v);                                                                        \
        __asm__("vmulax.xyzw ACC, $vf27, %1x" : "=l"(acc) : "j"(v_), "h"(state));                  \
        __asm__("vmadday.xyzw ACC, $vf28, %2y" : "=l"(acc) : "0"(acc), "j"(v_), "h"(state));       \
        __asm__("vmaddz.xyzw %0, $vf29, %2z" : "=&j"(r_) : "l"(acc), "j"(v_), "h"(state));         \
        r_;                                                                                        \
    })

/*
 * vu0_c60_acc(angle, vf15, acc): vu0_call_c60 that hands ACC on. The program writes ACC, and acc stands for it: one
 * variable for the calls and the next sum.
 * vu0_sum_after(v, weight, acc): vu0_sum_acc behind a program that wrote ACC. vadday.x writes only the x lane of ACC,
 * so acc is read as well as written, and the sum stays behind the calls.
 *
 * US listings (each function name once): 289 functions have both a call of 0xC60 and such a sum; in 135 a sum follows
 * a call within 60 instructions.
 * SN 2.95.3, tested 2026-12-24, func_L01_003CAD88 (944 bytes), the same C with only the two helpers changed:
 *   these helpers                                  exact
 *   vu0_call_c60, vu0_sum_acc or sum_lo_xyz    952 bytes
 *   vu0_call_c60, vu0_sum_xyz                  952 bytes
 *   vu0_call_c60, the sum with its slot         67 words differ
 * func_L01_003CAD88.
 */
#define vu0_c60_acc(angle, vf15, acc)                                        \
    __extension__({                                                          \
        vu0_q lanes_;                                                        \
        __asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle));                  \
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15");   \
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15"                         \
                : "=r"(lanes_), "=l"(acc) : "h"(vf15) : "vf15");             \
        lanes_;                                                              \
    })

#define vu0_sum_after(v, weight, acc)                                        \
    __extension__({                                                          \
        vu0_q sum_, v_ = (v), weight_ = (weight);                            \
        __asm__("vadday.x ACC, %1, %1y" : "+l"(acc) : "j"(v_));              \
        __asm__("vmaddz.x %0, %1, %2z"                                       \
                : "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc));             \
        sum_;                                                                \
    })

/*
 * vu0_lerp_acc(a, b, t, acc): vu0_lerp_xyz with the caller's acc, one variable for all lerps of the function, as in
 * vu0_sum_acc. With an acc of its own GCC overlaps two lerps and saves LO in between (mflo, mtlo).
 *
 * US listings (each function name once): 21 functions have two or more lerps (vaddax.xyz ACC, v, vf0x); none has an
 * mflo or mtlo.
 * SN 2.95.3, tested 2026-12-24, func_L05_004F3EC8 (1292 bytes), the same C with only this helper changed:
 *   this helper                       exact
 *   vu0_lerp_xyz                 1308 bytes
 *   an inline with s32 *acc      1308 bytes
 * func_L05_004F3EC8.
 */
#define vu0_lerp_acc(a, b, t, acc)                                           \
    __extension__({                                                          \
        vu0_q a_ = (a), b_ = (b), t_ = (t);                                  \
        __asm__("vaddax.xyz ACC, %1, $vf0x" : "=l"(acc) : "j"(a_));          \
        __asm__("vmsubax.xyz ACC, %2, %3x"                                   \
                : "=l"(acc) : "0"(acc), "j"(a_), "j"(t_));                   \
        __asm__("vmaddx.xyz %0, %2, %3x"                                     \
                : "+j"(a_) : "l"(acc), "j"(b_), "j"(t_));                    \
        a_;                                                                  \
    })

/*
 * vu0_spin_acc(v, q, acc), vu0_resize_acc(v, length, acc): vu0_spin and
 * vu0_resize_at with the caller's one s32 for ACC, as vu0_sum_acc has it, for a
 * vector that is turned and another that is resized in the same block. With
 * a variable for each GCC orders the two chains by chance, or refuses ("asm
 * needs too many reloads"). Macros, because through a pointer GCC writes a
 * copy of acc and the order is lost again. vopmsub only reads acc.
 *
 * US listings (each function name once): a turn followed by the vadday and
 * vrsqrt of a resize with no branch between: 97 sites in 61 functions, of
 * which func_L01_003D4270, func_L01_00426450 and func_L41_003BBA98 already
 * match with vu0_spin_back and vu0_resize_copy.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only these bodies changed;
 * differing words in func_L41_00412288:
 *   these helpers                                   0
 *   vu0_spin, a resize without acc or both         14
 *   the last vopmsub also writes acc               11
 *   the first vopmsub also writes acc               0  (21 bytes in func_L05_004D1228)
 *   inline functions with s32 *acc, vadday "+l"     2  (with near.c's C)
 *   the same, vadday "=l"                        size  (mflo, mtlo)
 * func_L41_00412288, func_L05_004D1228 (vu0_spin_acc).
 */
#define vu0_spin_acc(v, q, acc)                                             \
    __extension__({                                                         \
        vu0_q v_ = (v), q_ = (q), t_;                                       \
        __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(q_), "j"(v_));  \
        __asm__("vmaddaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(v_), "j"(q_)); \
        __asm__("vopmsub.xyz %0, %1, %2" : "=j"(t_) : "j"(v_), "j"(q_), "l"(acc));\
        __asm__("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q_), "j"(t_));  \
        __asm__("vmaddaw.xyz ACC, %1, $vf0w" : "+l"(acc) : "j"(v_));        \
        __asm__("vopmsub.xyz %0, %1, %2" : "+j"(v_) : "j"(t_), "j"(q_), "l"(acc));\
        v_;                                                                 \
    })

#define vu0_resize_acc(v, length, acc)                                      \
    __extension__({                                                         \
        vu0_q in_ = (v), out_, r_, product_, weight_, sum_, scale_, saved_[2];\
        s32 bits_, word_, state_;                                           \
        weight_ = vu0_ones();                                               \
        product_ = vu0_mul(in_, in_);                                       \
        __asm__("mfc1 %0, %1" : "=r"(word_) : "f"(length));                 \
        __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product_));       \
        __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum_) : "j"(weight_), "j"(product_), "l"(acc));\
        __asm__("qmtc2 %1, %0" : "=j"(scale_) : "r"(word_));                \
        r_ = in_;                                                           \
        __asm__("vrsqrt Q, %1x, %2x" : "=h"(state_) : "j"(scale_), "j"(sum_));\
        saved_[0] = sum_;                                                   \
        __asm__("qmfc2.ni %0, %1" : "=r"(bits_) : "j"(sum_));               \
        if (bits_) {                                                        \
            __asm__("vwaitq" : : );                                         \
            __asm__("vmulq.xyz %0, %0, Q" : "=j"(out_), "=h"(state_) : "0"(r_), "h"(state_));\
        } else {                                                            \
            __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out_) : "0"(in_));     \
        }                                                                   \
        out_;                                                               \
    })

/*
 * vu0_axis_quat(axis, half): the quaternion of a turn about a unit axis, half
 * the angle given: vu0_c60_apart, vmulx.xyz into a new vector, vsuby.w.
 * With vu0_scale_xyz (result in the axis' register) or vu0_call_c60
 * func_L41_00412288 has 71 words different.
 */
static __inline__ vu0_q vu0_axis_quat(vu0_q axis, f32 half) {
    s32 vf15;
    vu0_q quat, lanes;

    lanes = vu0_c60_apart(half, vf15);
    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(quat) : "j"(axis), "j"(lanes));
    return vu0_sub_y_w(quat, vu0_clear(), lanes);
}

/*
 * vu0_resize_own_ones(v, length): vu0_resize_at whose sum is made in the
 * variable of its ones: `sum = ones; vadday; sum = vmaddz(sum, squares)`, all
 * in one inline (vu0_sum_own_ones). For a resize in the same block as an earlier dot
 * product: the disc makes the ones again there (vmaxw vf3) although the
 * dot product reads them from a spill slot. With vu0_resize_at GCC knows
 * a register that still holds the ones and reads the slot twice; here the
 * only register that held them is overwritten.
 *
 * US listings (each function name once), resizes with a length: sum in the
 * register of the ones 452 sites in 363 functions, in another 908. A second
 * sum before it in the same block and a vmaxw of its own: 47 sites in 42
 * functions (func_00417038, func_0043B0A0, func_0043CB90, func_0043F308 ..).
 *
 * SN 2.95.3, tested 2026-12-24 in func_L05_004D1228 (2108 bytes), only the
 * resize changed: this 0; vu0_resize_at 2104 and vu0_resize_copy 2100
 * bytes long. The normalize of the same function must
 * keep vu0_ones (with vu0_sum_own_ones there too: 2112 bytes long).
 */
static __inline__ vu0_q vu0_sum_own_ones(vu0_q products) {
    vu0_q sum;
    s32 acc;

    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(sum));
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(products));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(sum), "j"(products), "l"(acc));
    return sum;
}
static __inline__ vu0_q vu0_resize_own_ones(const vu0_q *v, f32 length) {
    vu0_q out, r, sum;
    vu0_q saved[2];
    s32 bits, q;

    vu0_resize_begin(v, length, vu0_sum_own_ones(vu0_square(out)), r, out, sum, q);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

/*
 * vu0_axis_xyz(v, x): x, y and z of v times the x lane of x, in a register of
 * its own, W left open for vu0_sub_y_w: the quaternion of a turn around an
 * axis that is used again. vu0_scale_xyz changes v in place. The same
 * statement stands inside vu0_quat_between.
 *
 * US listings (each function name once): vmulx.xyz with a result register
 * other than its first operand at 147 sites in 73 functions; at 96 of them, in
 * 54 functions, vsuby.w into the result follows within seven instructions.
 *
 * SN 2.95.3, tested 2026-12-24, func_L05_004D21E8 with only this body
 * changed, at a time when other places still differed too; differing bytes:
 *   this helper            168
 *   vu0_scale_xyz          268
 * func_L05_004D21E8 (exact with it), func_L01_0042C730 (near).
 */
static __inline__ vu0_q vu0_axis_xyz(vu0_q v, vu0_q x) {
    vu0_q r;
    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(r) : "j"(v), "j"(x));
    return r;
}

/*
 * vu0_sum4_acc(v, weight, acc): vu0_sum_acc over all four lanes: the squared
 * length of a quaternion, or a dot product of two. acc is the caller's
 * variable for ACC. One asm per instruction.
 *
 * US listings (each function name once, frontbin copies left out):
 * vadday.x, vmaddaz.x, vmaddw.x 22 times in 14 functions; at 11 other
 * instructions stand between the three (func_0043C838, func_0043E500,
 * func_0043F680, func_0043F8B8, func_0045BFA0, func_0045C3A0,
 * func_L01_003D7900), which one asm cannot give.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed; differing bytes in
 * func_L01_00406718:
 *   this helper                          0
 *   the three in one asm, own output    28
 *   the same, output in the weight      10
 *   the same, output tied to the weight 10
 * func_L01_00406718.
 */
#define vu0_sum4_acc(v, weight, acc)                                         \
    __extension__({                                                          \
        vu0_q sum_, v_ = (v), weight_ = (weight);                            \
        __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_));              \
        __asm__("vmaddaz.x ACC, %1, %2z"                                     \
                : "+l"(acc) : "j"(weight_), "j"(v_));                        \
        __asm__("vmaddw.x %0, %1, %2w"                                       \
                : "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc));             \
        sum_;                                                                \
    })

/*
 * vu0_quad_xy(x, y): vu0_xy_floats as a quadword, the low word moved first.
 * It is to vu0_xy_floats what vu0_quad_floats is to vu0_pair_floats: the
 * allocator ranks a register by its size too.
 * US listings (each function name once), pextlw of two mfc1: the low word is
 * moved first at 254 sites in 209 functions, the high one at 1006.
 * SN 2.95.3, tested 2026-12-24, the same C with only the two halves changed; differing bytes in
 * func_L02_004032A0:
 *   vu0_quad_xy, vu0_z_float_q       0
 *   vu0_quad_floats, vu0_z_float_q   3
 *   vu0_xy_floats, vu0_z_float_q     6
 *   vu0_xy_floats, vu0_z_float       9
 *   vu0_pair_floats, vu0_z_float    11
 *   with vu0_z_and_zero           size
 * func_L02_004032A0.
 */
static __inline__ vu0_q vu0_quad_xy(f32 x, f32 y) {
    vu0_q pair;
    s32 a, b;
    __asm__("pextlw %2, %4, %3" : "=r"(a), "=r"(b), "=r"(pair) : "r"(x), "r"(y));
    return pair;
}

/*
 * vu0_lane_z_plain(v): the z lane by lwc1, as vu0_lane_z, without its scratch
 * register. With two outputs GCC cannot write the result into the caller's
 * variable: it keeps a second one. Retail has the plain form where the lane
 * stays in one $f register over calls (func_00514AA0, `lwc1 $f20, 0xE8($sp)`;
 * func_L01_004674E0). Same C of func_00514AA0 (2,416 bytes):
 *   this helper                              MATCH
 *   vu0_lane_z                               2408 bytes
 *   this helper with "m"                     454 bytes differ
 *   vu0_load_f through a pointer to the lane 2420 bytes
 */
static __inline__ f32 vu0_lane_z_plain(vu0_q v) {
    f32 r;

    __asm__("lwc1 %0, 8+%1" : "=f"(r) : "m*r"(v));
    return r;
}

/*
 * vu0_zero_and_y(y): the low half (0, y) of a vector (0, y, z, 0) made of float variables: vu0_z_and_zero(z) for the
 * other half, with the zero as the low word. Same operands, same early clobbers and the same refused "F": with both
 * halves side by side, reload keeps the zero of one site and copies it (`daddu t3, a3, $zero`) for the next.
 *
 * US listings (each function name once): pextlw of one mfc1 (high word) and a zero (low word) at 19 sites in 12
 * functions.
 *
 * SN 2.95.3, func_L00_00596C30 (1732 bytes, two sites, one in a loop), only this body changed:
 *   this helper                            0
 *   the zero loaded first (%4, %3)         4 words
 *   plain "=r" scratches (vu0_pair_mixed)  146 words (the copy of the zero is missing)
 *   one scratch                            160 words
 *   zero as a plain "r" (0.0f or 0)        size
 */
static __inline__ vu0_q vu0_zero_and_y(f32 y) {
    vu0_q pair;
    s32 a, b;
    __asm__("pextlw %2, %3, %4" : "=&r,&r"(a), "=&r,&r"(b), "=r,r"(pair) : "r,r"(y), "r,!F"(0.0f));
    return pair;
}

/*
 * vu0_add_z_lit(v, value): v with a constant float added to z, the constant
 * built right in front of the vaddx.z (li.s and vaddx.z in one block).
 *
 * loop.c moves a constant out of a loop with a call when
 * (free registers + 1 - 3 for each one moved before) x its life >= the
 * instructions of the loop. That is about 70 here, so in a loop of 120 only a
 * constant with a life of ONE stays inside. vu0_add_z(v, vu0_lit_x(value))
 * gives it a life of 4 (the copy of v and two block notes lie between), and
 * vu0_lit_x inside the operand list of the vaddx.z a life of 2.
 *
 * US listings (each function name once): 13 constants for a qmtc2 stand in the
 * first block of a loop; 3 of them go to a vaddx.z: func_L01_003FE648,
 * func_L01_00406F30, func_L41_004443E8.
 *
 * SN 2.95.3, func_L41_004443E8 (1020 bytes), tested 2026-12-24, the same C
 * with only this line changed:
 *   this helper                                          0
 *   vu0_add_z(v, vu0_lit_x(1.5f))                     1024 bytes
 *   vu0_add_z(v, vu0_const_x(0x3FC00000))             1024 bytes
 *   vu0_add_z(v, vu0_scalar(0x3FC00000))              1024 bytes
 *   vaddx.z with "j"(vu0_lit_x(1.5f)) as operand      1024 bytes
 */
#define vu0_add_z_lit(v, value) __extension__({                    \
    vu0_q v_ = (v), x_;                                            \
    __asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value)));          \
    __asm__("vaddx.z %0, %0, %1x" : "+j"(v_) : "j"(x_));            \
    v_; })

/*
 * vu0_scale_lit(v, value): x, y and z of v times a constant float, the
 * constant built right in front of the vmulx.xyz. It is vu0_add_z_lit with
 * another instruction: loop.c moves a constant out of a loop with a call
 * unless its life is ONE, and every inline or macro argument adds to it.
 *
 * US and level listings: 71 functions build a constant for a vmulx.xyz inside
 * a loop of more than 70 lines (w/func_L01_00475F18/o128).
 *
 * SN 2.95.3, func_L01_00475F18 (740 bytes), tested 2026-12-24, the same C
 * with only this expression changed; differing words, "size" for the length:
 *   this helper                                  0
 *   vu0_scale_xyz(v, vu0_lit_x(0.1f))           41
 *   vu0_scale_xyz(v, vu0_const_x(0x3DCCCCCD))   41
 *   vu0_scale_apart_xyz(v, vu0_lit_x(0.1f))     41
 *   vu0_scale_xyz(v, vu0_scalar(0x3DCCCCCD))  size
 *   vu0_scale_f(v, 0.1f)                      size
 * func_L01_00475F18, func_L01_00409B20.
 */
#define vu0_scale_lit(v, value) __extension__({                    \
    vu0_q v_ = (v), x_;                                            \
    __asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value)));          \
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(v_) : "j"(x_));          \
    v_; })

/*
 * vu0_resize_in(v, length, saved), vu0_resize_copy_in(v, length, saved): a
 * vector resized to a length, the sum kept in the CALLER's saved[0], as
 * vu0_sqrt has it. A helper's own slot always comes last in the frame; in
 * these functions the disc has it in front of the caller's other locals
 * (func_L15_004CC630: pair at sp+0, the resizes' slot at sp+0x10, the line's
 * ends at sp+0x30). The bodies are the ones of vu0_resize_at by value and of
 * vu0_resize_copy; nothing else changes.
 *
 * From qmtc2 to the test, vu0_resize_in stands on one source line: ps2eeas
 * puts nops before a vrsqrt that starts a line, and the disc has none in
 * func_L01_00475F18, where the next resize's vmaxw is scheduled above it.
 *
 * SN 2.95.3, tested 2026-12-24, differing words with only the helper changed:
 *   func_L15_004CC630 (976 bytes): these 0, a slot of the helper's own 15
 *   func_L01_00475F18 (740): these 0, the vrsqrt on a line of its own 748 bytes
 * func_L15_004CC630, func_L01_00475F18, func_L01_00409B20.
 */
static __inline__ vu0_q vu0_resize_in(vu0_q v, f32 length, vu0_q *saved) {
    vu0_q out, r, product, weight, sum, scale;
    s32 bits, word, acc, q;

    weight = vu0_ones();
    product = vu0_mul(v, v);
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); r = v; __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum)); saved[0] = sum; __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum)); if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r), "h"(q));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(v));
    }
    return out;
}

static __inline__ vu0_q vu0_resize_copy_in(vu0_q v, f32 length, vu0_q *saved) {
    vu0_q weight = vu0_ones();
    vu0_q r, sum;
    s32 bits, state;

    vu0_resize_start(v, length, weight, r, sum, state);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(state));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/*
 * vu0_mul_xyz(v, other): x, y and z times another vector's, in v's own
 * register, so w stays. vu0_mul writes all four lanes (vmul.xyzw, another
 * word). func_00448EA8, func_L01_00549EE0.
 */
static __inline__ vu0_q vu0_mul_xyz(vu0_q v, vu0_q other) {
    __asm__("vmul.xyz %0, %0, %1" : "+j"(v) : "j"(other));
    return v;
}

/*
 * vu0_turn4_self(v, m): vu0_turn4 with the result in v's own register, as
 * vu0_turn_self is to vu0_turn: `vmaddw.xyzw vfN, m3, vfNw`. SN 2.95.3,
 * func_L01_00549EE0 (196 bytes): this helper 0, vu0_turn4 94 bytes differ.
 * func_00448EA8, func_L01_00549EE0 (the world-to-screen routine).
 */
static __inline__ vu0_q vu0_turn4_self(vu0_q v, const vu0_q *m) {
    s32 acc;
    __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
    __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
    __asm__("vmaddw.xyzw %0, %2, %0w" : "+j"(v) : "l"(acc), "j"(m[3]));
    return v;
}

/*
 * vu0_sqrt_in_slot(sum, saved): vu0_sqrt with Q in the caller's saved[1], the
 * slot that the root goes to. For a length in a loop that calls nothing:
 * loop.c moves the two stores of vu0_sqrt behind such a loop, since nothing
 * reads the slots, and the disc stores both on every pass. With Q here and
 * ACC in saved[0] (vu0_sum_slot_xyz) each slot is written twice in the loop,
 * and GCC leaves such a store in place. The slot also does not collide with
 * an integer division in the same block, as HI does (func_L01_00466838).
 *
 * SN 2.95.3, func_L10_004D3FA8 (172 bytes), only the helpers changed:
 *   vu0_sum_slot_xyz with this helper      0
 *   vu0_sum_acc with this helper          78 bytes differ
 *   vu0_sum_acc with vu0_sqrt            192 bytes
 *   vu0_sum_acc with vu0_sqrt_slot_x     168 bytes
 * func_L10_004D3FA8, func_L01_00466838.
 */
static __inline__ vu0_q vu0_sqrt_in_slot(vu0_q sum, vu0_q *saved) {
    vu0_q root;
    saved[0] = sum; __asm__("vsqrt Q, %1x" : "=m"(saved[1]) : "j"(sum)); __asm__("vwaitq" : : "m"(saved[1])); __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "m"(saved[1])); saved[1] = root;
    return root;
}

/*
 * vu0_moved(a, b, tolerance): whether a and b differ by more than the
 * tolerance in x, y or z. |a - b| less the tolerance is written to vf0, only
 * for its flags; five vnops later the MAC flags (vi17) hold the
 * sign flags of the lanes in bits 4 to 7 and the zero flags in bits 0 to 3
 * (w first, so 0xE is x, y and z). A lane that is below or at the tolerance has one of the two set.
 *
 * US listings (each function name once): 16 sites in 10 functions.
 * func_L01_004BE540, matched with a block of its own, is the same test as a
 * function. The other 9 have it inline; at two of them other instructions
 * stand between vsub, vabs, vsubx and cfc2 (func_L00_00612DC8,
 * func_L00_0060CF30). The vsubx and its vnops are adjacent everywhere.
 *
 * state stands for the MAC flags, which vsubx writes and cfc2 reads.
 * No instruction names it. It is in HI, which nothing around it uses, as the
 * ACC operand of vu0_turn is in LO.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing words, "size" where the length differs, "-" where cc1 runs out
 * of vector registers:
 *   A func_L00_00612DC8, B func_L02_00550CF8, C func_L00_0060CF30
 *                                              A     B     C
 *   this helper                                0     0     0
 *   state in LO                                0     0     0
 *   state in "r"                               0     6     6
 *   vsubx, vnops and cfc2 in one asm           6     6    13
 *   vsub.xyz by vu0_sub_xyz                   18  size    10
 *   gap as "=&j"                               0     -     0
 *   one asm of all                            21     -  size
 * func_L00_00612DC8, func_L02_00550CF8, func_L00_0060CF30.
 */
static __inline__ s32 vu0_moved(vu0_q a, vu0_q b, vu0_q tolerance) {
    s32 flags;
    s32 state;
    vu0_q gap;

    __asm__("vsub.xyz %0, %1, %2" : "=j"(gap) : "j"(a), "j"(b));
    __asm__("vabs.xyz %0, %0" : "+j"(gap));
    __asm__("vsubx.xyz $vf0, %1, %2x\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop" : "=h"(state) : "j"(gap), "j"(tolerance));
    __asm__("cfc2.ni %0, $vi17" : "=r"(flags) : "h"(state));
    flags |= flags >> 4;
    return (flags & 0xE) != 0xE;
}

/*
 * vu0_call_c88(angle, vf15): the program at 0xC88 (sine), called like
 * vu0_call_c60. US main and level_01 listings: 6 calls (0xC78: 10, 0xC60: 1,207).
 * func_L01_00500C70 (620 bytes), SN 2.95.3, tested 2026-12-24:
 *   this macro, with or without "lo"                              exact
 *   one asm (vu0_mp_c88 of L01_004B99D0.c)                        li.s and mtc1 zero in other places
 */
#define vu0_call_c88(angle, vf15)                                            \
    __extension__({                                                          \
        vu0_q word_;                                                         \
        __asm__("mfc1 %0, %1" : "=r"(word_) : "f"(angle));                   \
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(word_) : "vf15");    \
        __asm__("vcallms 0xC88\n\tqmfc2.i %0, $vf15"                         \
                : "=r"(word_) : "h"(vf15) : "vf15", "lo");                  \
        word_;                                                               \
    })

/*
 * vu0_axis_turn(axis, half, word) and vu0_axis_done(word)
 *
 * US listings (each function name once): `beq rA,$0; addi rB,rA,-1; beq rB,$0; nop` with vaddx.z/.y/.x by vf15x and vsuby.w by
 * vf15y behind it: func_L04_0049CB00, func_L04_0049CBF0, func_L04_0049D2F8, func_L04_0049F750, func_L04_00498088,
 * func_L01_004E97E0, func_L01_004EA598, func_L01_004EE7E0, func_L01_004FC938, func_L01_004FD808 and func_L02_004CA368. The
 * branches never carry a compiler instruction in a slot and never go away for a constant axis, and addi is an instruction
 * that GCC does not write: they are the library's own assembly.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only the helper changed; differing bytes:
 *                                            0049CB00   0049CBF0
 *   this helper                                   0          0
 *   word an s32 or s64                           20         11
 *   $vf15 as an input only                        7
 *   mfc1 to word in an asm of its own          size         11
 *   vsuby.w in an asm of its own                 li and vsub in other places
 *   the asm volatile                             li and vsub in other places
 */
/*
 * vu0_axis_turn(axis, half, word): the quaternion of a turn about one axis; axis is 0 for x, 1 for y and 2 for z, half is
 * half the angle. The sine goes to the lane that the branches pick, the cosine to w. word is a scratch variable of the
 * caller, who gives it to vu0_axis_done after storing the result: the library leaves it in $vf21.
 */
#define vu0_axis_turn(axis, half, word)                                                         \
    __extension__({                                                                             \
        s32 axis_ = (axis);                                                                     \
        vu0_q turn_ = vu0_clear();                                                              \
        s32 vf15_;                                                                              \
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15_) : "r"(half) : "vf15");                   \
        __asm__("vcallms 0xC60\n\t.set noreorder\n\tbeq %3, $0, 1f\n\taddi %1, %3, -1\n\t"      \
                "beq %1, $0, 2f\n\tnop\n\tb 3f\n\tvaddx.z %0, %0, $vf15x\n"                    \
                "2:\tb 3f\n\tvaddx.y %0, %0, $vf15x\n"                                         \
                "1:\tvaddx.x %0, %0, $vf15x\n"                                                 \
                "3:\n\t.set reorder\n\tvsuby.w %0, %0, $vf15y"                                   \
                : "+j"(turn_), "=&r"(word), "=h"(vf15_) : "r"(axis_), "2"(vf15_) : "vf15");      \
        turn_;                                                                                  \
    })

static __inline__ void vu0_axis_done(vu0_q word) {
    __asm__ __volatile__("qmtc2.ni %0, $vf21" : : "r"(word) : "vf21");
}

/*
 * vu0_turn_acc(v, m, acc): vu0_turn (v by the three rows of m, v.w in w)
 * with ACC in the caller's variable, for two turns that stand close
 * together: with one variable for both GCC cannot mix their steps. With
 * vu0_turn each has its own, GCC moves the second vmulax into the first turn
 * and saves LO round it (mflo, mtlo).
 *
 * US listings (each function name once): 391 turns with the row w from vf0;
 * in 42 functions two of them stand within 24 instructions.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * func_0046C220 (500 bytes), differing bytes, "size" where the length
 * differs:
 *   this helper                        0
 *   vu0_turn                        size
 *   vu0_turn_open                   size
 */
#define vu0_turn_acc(v, m, acc)                                                \
    __extension__({                                                            \
        vu0_q v_ = (v), r_;                                                    \
        const vu0_q *m_ = (m);                                                 \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m_[0]), "j"(v_)); \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m_[1]), "j"(v_)); \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m_[2]), "j"(v_)); \
        __asm__("vmaddw.xyzw %0, $vf0, %2w" : "=&j"(r_) : "l"(acc), "j"(v_));  \
        r_;                                                                    \
    })

/*
 * vu0_turn_row_clear(v, m, acc): v.x * m[0] + v.y * m[1] + v.z * m[2] in
 * xyz, with 0 in w. One row of the product of two 3x3 matrices. acc is an
 * s32 of the caller, one for all rows, as in vu0_turn_row: it stands for
 * ACC, so that the three rows never mix; no code comes from it.
 *
 * US listings: `vsub.w rX, rX, rX` behind vmaddz.xyz at 6 sites, all in
 * func_L01_004B9808 (two products); in 4 of them other instructions stand
 * between the steps.
 *
 * SN 2.95.3, tested 2026-12-24 in func_L01_004B9808, the same C with only
 * this body changed; words that differ, "size" where the length differs:
 *   this helper                              0
 *   acc in "r"                               0
 *   vmaddz.xyz and vsub.w in one asm        52
 *   one asm of all four                   size
 *   no acc                                size
 *   an acc of its own for each row        size
 * func_L01_004B9808.
 */
#define vu0_turn_row_clear(v, m, acc)                                                        \
    __extension__({                                                                          \
        vu0_q r_;                                                                            \
        __asm__("vmulax.xyz ACC, %1, %2x" : "=l"(acc) : "j"((m)[0]), "j"(v));                \
        __asm__("vmadday.xyz ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"((m)[1]), "j"(v));     \
        __asm__("vmaddz.xyz %0, %2, %3z" : "=j"(r_) : "l"(acc), "j"((m)[2]), "j"(v));        \
        __asm__("vsub.w %0, %0, %0" : "+j"(r_));                                             \
        r_;                                                                                  \
    })

/*
 * vu0_resize_into(r, v, length): vu0_resize_copy whose result is written
 * straight to the caller's variable r in both arms. For a vector that keeps
 * its value on another path (`if (far > limit) gap = resize(gap, ..)`): as a
 * function's result it is one more variable that is copied to r at the end,
 * and the two take other registers.
 *
 * SN 2.95.3, tested 2026-12-24, func_L05_00488268 (1804 bytes), only the
 * resize changed:
 *   this macro                                       0
 *   gap = vu0_resize_copy(offset, l)          15 words
 *   gap = vu0_resize_copy(vu0_from_quad(..))  +8 bytes
 *   gap = vu0_resize_at(&offset, l)           +8 bytes
 * func_L05_00488268, func_00452E98, func_L01_004292E8.
 */
#define vu0_resize_into(r, v, length)                                                 \
    {                                                                             \
        vu0_q v_ = (v), weight_ = vu0_ones(), sum_;                               \
        vu0_q saved_[2];                                                          \
        s32 bits_, state_;                                                        \
        vu0_resize_start(v_, length, weight_, r, sum_, state_);                   \
        saved_[0] = sum_;                                                         \
        __asm__("qmfc2.ni %0, %1" : "=r"(bits_) : "j"(sum_));                     \
        if (bits_) {                                                              \
            __asm__("vwaitq" : : "h"(state_));                                    \
            __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v_));                   \
        } else {                                                                  \
            __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));                         \
        }                                                                         \
    }

/*
 * vu0_resize_at_acc(v, length, acc): vu0_resize_at whose sum uses the
 * caller's ACC variable, for resizes that stand in one block with crosses
 * and turns (vu0_cross_acc, vu0_spin_acc). The "hi" clobber at vmulq says
 * that Q is gone; as a second output it would count the vector twice.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * words that differ, "size" where whole blocks move:
 *   A func_00452E98, B func_L01_004292E8      A     B
 *   this helper                               0     0
 *   "=h"(q) output, no "hi" clobber          26     0
 *   neither                                  60    64
 *   vu0_copy for out = r                     75    95
 *   vu0_sum_lo_xyz (ACC of its own)        size  size
 * func_00452E98, func_L01_004292E8.
 */
static __inline__ vu0_q vu0_resize_at_acc(const vu0_q *v, f32 length, s32 *acc) {
    vu0_q weight = vu0_ones();
    vu0_q out, r, sum, scale;
    vu0_q saved[2];
    s32 bits, q, word;

    r = *v;
    word = vu0_word(length);
    __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));
    out = r;
    sum = vu0_sum_acc(vu0_square(out), weight, *acc);
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r) : "hi");
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

/*
 * vu0_turn4_row(v, x, y, z, w, acc): v by four rows that are variables, all
 * four lanes: one row of the product of two 4x4 matrices. It is vu0_turn_row
 * with the fourth row. acc is an s32 of the caller, one for the whole
 * product, as there: it stands for ACC, so that the rows never mix. The rows
 * are the asm's own operands: each is loaded once for the whole product, also
 * when the result goes over one of the two matrices.
 *
 * In a loop over points acc may be a local of the loop's body; the first row
 * by value is what a caller needs that reads it by an address of its own.
 *
 * US listings (each function name once): four vmaddw.xyzw in a row with the
 * same register for the fourth row, not vf0, at 53 sites in 35 functions;
 * a point by four rows with the first one read through another base register
 * than the other three at 29 sites in 15 functions.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only the product changed;
 * the length it gives, or the differing words where the length is right:
 *   A func_0051B730 (820 bytes), B func_L01_004292E8 (1608),
 *   C func_L15_004E0C40 (6132, 16 turns)
 *                                               A      B      C
 *   this helper                                 0      0      0
 *   vu0_turn4                                   -      1   6124
 *   vu0_turn4_acc, stores at once             868      -      -
 *   an inline function with these four asms   916      -      -
 *   the result as "=&j"                       828      -      -
 *   vmulax as a volatile asm                  824      -      -
 *   one asm of all four                       816      -      -
 * func_0051B730, func_L01_004292E8, func_L15_004E0C40.
 */
#define vu0_turn4_row(v, x, y, z, w, acc)                                                 \
    __extension__({                                                                      \
        vu0_q r_;                                                                        \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v));                \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v));     \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v));     \
        __asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r_) : "l"(acc), "j"(w), "j"(v));        \
        r_;                                                                              \
    })

/*
 * vu0_cross_onto(v, a): a cross product written over its second operand,
 * *v = a x *v in xyz: `vopmsub.xyz vN, vN, vM`, with no copy of the vector in
 * front. vu0_cross_xyz(v, a, v) has a result of its own, and the vmove to it
 * stays, because the same instruction still reads v.
 *
 * US listings (each function name once): 24 sites in 15 functions. Two crosses
 * in a row by vu0_cross_acc with one shared acc give the same instructions
 * (func_L01_004FBBF8, func_L01_004E7D20); this is for a cross that a resize follows.
 *
 * SN 2.95.3, tested 2026-12-24 in func_L01_0043FD28 (700 bytes): this helper
 * 0; vu0_cross_xyz and vu0_cross_acc by value or by address, with one
 * variable or two (ten forms), all keep the vmove.
 * func_L01_0043FD28, func_L01_00446DF8.
 */
static __inline__ void vu0_cross_onto(vu0_q *v, vu0_q a) {
    s32 acc;
    __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(*v));
    __asm__("vopmsub.xyz %0, %0, %3" : "=j"(*v) : "l"(acc), "0"(*v), "j"(a));
}

/*
 * cvtws_asm(x), cvtsw_asm(x): `cvt.w.s` and `cvt.s.w` on a value that stays
 * in an FPU register. x - cvtsw_asm(cvtws_asm(x)) is the part of x behind the
 * point. rac3-decomp's include/vu0.h has both.
 *
 * US listings (each function name once): the result of a cvt.w.s read by a
 * cvt.s.w without leaving the FPU at 4 sites. The two are adjacent in
 * func_00477680 and func_L01_0044D2B8 (trunc_float_asm, one asm) and have
 * other instructions between them in func_005136E8 and func_L01_003CA6E0,
 * which one asm cannot give. A C cast goes through a general register.
 * func_005136E8.
 */
static __inline__ f32 cvtws_asm(f32 x) {
    f32 r;
    __asm__("cvt.w.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static __inline__ f32 cvtsw_asm(f32 x) {
    f32 r;
    __asm__("cvt.s.w %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/*
 * vu0_call_c78(angle, vf15, acc): the program at 0xC78 (cosine), called like
 * vu0_call_c60. acc is the caller's variable for ACC, which the program
 * overwrites. US listings (each function name once): 7 calls in 7 functions.
 * SN 2.95.3, tested 2026-12-24 in func_L01_00569CB0 (492 bytes), differing
 * words: this macro 0, a clobber of LO in place of acc 16, neither 484 bytes.
 * func_L01_00569CB0.
 */
#define vu0_call_c78(angle, vf15, acc)                                       \
    __extension__({                                                          \
        vu0_q word_;                                                         \
        __asm__("mfc1 %0, %1" : "=r"(word_) : "f"(angle));                   \
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(word_) : "vf15");    \
        __asm__("vcallms 0xC78\n\tqmfc2.i %0, $vf15"                         \
                : "=r"(word_), "+l"(acc) : "h"(vf15) : "vf15");              \
        word_;                                                               \
    })

/*
 * vu0_add_zf(v, word): v with the float of a 32-bit word added to z, transfer
 * and vaddx.z as one asm, like vu0_scale_f. US listings (each function name
 * once): the pair stands together, written back to v, at 156 sites in 114
 * functions; func_L01_004E5A70 and func_L01_004A99A8 have it written out.
 * SN 2.95.3, tested 2026-12-24 in func_L04_00486918 (244 bytes), differing
 * bytes: this helper 0, vu0_add_z with vu0_const_x 13, vu0_add_z_lit 13 (vf1
 * and vf2 change places).
 * func_L04_00486918.
 */
static __inline__ vu0_q vu0_add_zf(vu0_q v, s32 word) {
    vu0_q x;
    s64 bits = word;
    __asm__("qmtc2 %2, %1\n\tvaddx.z %0, %0, %1x" : "+j"(v), "=&j"(x) : "r"(bits));
    return v;
}

/*
 * vu0_turn_point_acc(v, x, y, z, origin, acc): vu0_turn_point with the
 * caller's one variable for ACC, as in vu0_turn_acc.
 * vu0_normalize_sum(unit, sum): vu0_normalize with the length's square added
 * up by the caller, by vu0_sum_acc with that same variable. A turn and a sum
 * in one block then keep their order.
 *
 * US listings (each function name once): 123 sites of vu0_turn_point in 58
 * functions, 39 in 16 with another ACC chain behind them in the same block;
 * a vrsqrt with vf0.w whose sum follows another ACC chain in one block: 146
 * sites in 105 functions.
 *
 * SN 2.95.3, tested 2026-12-24 in func_L01_003CE868 (484 bytes), the same C
 * with only these changed: both helpers 0; vu0_turn_point, vu0_normalize,
 * both of them, or vu0_normalize_sum of a vu0_sum_lo_xyz: 500 bytes.
 * func_L04_004DCF70 (1168 bytes) takes the sum of vu0_square(unit): with
 * vu0_normalize 1164 bytes.
 * func_L01_003CE868, func_L04_004DCF70 (vu0_normalize_sum).
 */
#define vu0_turn_point_acc(v, x, y, z, origin, acc)                                      \
    __extension__({                                                                      \
        vu0_q r_, p_ = (v), x_ = (x), y_ = (y), z_ = (z), w_ = (origin);                 \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x_), "j"(p_));              \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y_), "j"(p_));   \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z_), "j"(p_));   \
        __asm__("vmaddw.xyzw %0, %2, $vf0w" : "=j"(r_) : "l"(acc), "j"(w_));             \
        r_;                                                                              \
    })

static __inline__ void vu0_normalize_sum(vu0_q *unit, vu0_q sum) {
    vu0_q saved[2];
    s32 bits, q;

    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        vu0_q r;
        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
        *unit = r;
    } else {
        vu0_q zero;
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        *unit = saved[1] = zero;
    }
}

/*
 * vu0_lane_y_fp(v): vu0_lane_y whose result asks for a float register from
 * the start ("mr" for "m*r"). With "m*r" GCC's register class pass finds no
 * alternative that fits a vector which is still a variable, and gives the
 * result no class: a y that goes only into a pextlw then lives in a general
 * register, and the mfc1 comes early.
 *
 * US listings (each function name once): the y lane of a vector stored to the
 * stack, read by lwc1 and used only by one mfc1: 8 sites in 7 functions
 * (func_00523B40 two, func_0052D598, func_L01_004A2570, func_L01_004D0BF8,
 * func_L04_004DD458, func_L41_00417BB8, func_L41_0043AE70).
 *
 * SN 2.95.3, tested 2026-12-24 in func_L04_004DD458 (1948 bytes), the same C
 * with only this read changed; differing words, or the length it gives:
 *   this helper                       0
 *   vu0_lane_y ("m*r", scratch)      28
 *   "m*r", no scratch                28
 *   "mr", no scratch                  7
 *   "m", scratch or not            1956 bytes
 *   vec_y                          1956 bytes
 *   vu0_load_f, or a C load        does not compile (frame offsets)
 * It cannot replace vu0_lane_y: func_L01_004954B8 needs "m*r" (with "mr" a
 * vector lands in vf17); func_L01_00457260, func_L01_004674E0 and
 * func_L01_0046FC98 are exact with both.
 * func_L04_004DD458.
 */
static __inline__ f32 vu0_lane_y_fp(vu0_q v) {
    f32 r;
    s32 a;
    __asm__("lwc1 %0, 4+%2" : "=f"(r), "=&r"(a) : "mr"(v));
    return r;
}

/*
 * vu0_root2_q(): vu0_root2_x with the word as a quadword. Where the word lives
 * over a call, the compiler saves a quadword register with sq and an s32 with
 * sd: retail saves the register of `lui sN, 0x3FB5` with sq in 49 functions
 * (US listings, each function name once), 28 of them with `ori sN, sN` and no
 * copy, which is this form.
 *
 * SN 2.95.3, tested 2026-12-24 in func_L01_0047BF18 (1324 bytes): exact with
 * this helper, not with vu0_root2_x, which saves the word with sd.
 * func_L01_0047BF18.
 */
static __inline__ vu0_q vu0_root2_q(void) {
    vu0_q x;
    vu0_q word;
    __asm__("lui %0, 0x3FB5" : "=r"(word));
    __asm__("ori %0, %0, 0x4F3" : "+r"(word));
    __asm__("qmtc2 %1, %0" : "=j"(x) : "r"(word));
    return x;
}

/*
 * vu0_load_w(field): the quadword (0, 0, 0, w) whose w is a float in memory,
 * `lw a; dsll32 b, a, 0` and the pcpyld of vu0_upper: the w lane's twin of
 * vu0_load_x. A macro, so that the operand is the field itself.
 *
 * US listings (main and levels, each function name once): lw directly in
 * front of the dsll32 of its register, then the pcpyld with $zero, at 8 sites
 * in 7 functions, always into a second register: func_004929D8, func_004F8228,
 * func_L01_003DB0F8, func_L01_0049BBA0, func_L01_00501E90, func_L15_004EAE48
 * and func_L04_0049CCE8 (two sites). Never into the same register.
 *
 * SN 2.95.3, func_L04_0049CCE8 (1056 bytes), tested 2026-12-24, only this
 * body changed; differences of the compiler's text, 54 of them in every form:
 *   this macro                                         54
 *   vu0_w_float(field): lwc1 and mfc1                 112
 *   vu0_upper((u64)vu0_word(field) << 32)             112
 *   vu0_upper((u64)vu0_load_x(field) << 32)           117
 *   dsll32 asm on an s32, the lw left to the compiler  79
 * func_L04_0049CCE8.
 */
#define vu0_load_w(value)                                 \
    __extension__({                                       \
        u64 zw_;                                          \
        s32 w_;                                           \
        __asm__("lw %0, %2\n\tdsll32 %1, %0, 0"           \
                : "=r"(w_), "=r"(zw_) : "m"(value));      \
        vu0_upper(zw_);                                   \
    })

/*
 * vu0_resize_open_in(v, length, saved): vu0_resize_in with the squared length
 * stored to saved[0] BEFORE the root is started. Between vrsqrt and vwaitq
 * nothing else is written, so the root's line holds only qmtc2 and vrsqrt
 * (@divpad then gives the two nops).
 * US listings (each function name once), vrsqrt with a length: the sum is
 * read, stored and only then used at 40 sites in 35 functions, 1137 sites have
 * it after the root.
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed; "size"
 * where the length differs. A func_L01_00496A08, B func_L15_004CC630,
 * C func_L15_004E6978, D func_L01_00409E08, E func_L01_00475F18
 *                       A     B     C     D     E
 *   this helper         0     0     0  size  size
 *   vu0_resize_in    size     0     0     0     0
 * func_L01_00496A08; func_L15_004CC630 and func_L15_004E6978 are exact with
 * either.
 */
static __inline__ vu0_q vu0_resize_open_in(vu0_q v, f32 length, vu0_q *saved) {
    vu0_q out, r, product, weight, sum, scale;
    s32 bits, word, acc, q;

    weight = vu0_ones();
    product = vu0_mul(v, v);
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
    r = v;
    saved[0] = sum;
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r), "h"(q));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(v));
    }
    return out;
}

/*
 * vu0_call_c60_vf(angle, vf15): vu0_call_c60 with the caller's variable in a
 * vector register. In vu0_call_c60 the variable is in HI, so a `div` whose
 * remainder is still waiting there holds the calls back. US listings (each
 * function name once): mfhi behind one to three calls that follow its div in
 * func_L01_0049B660, func_L01_0052EBD0, func_L13_004DCD48,
 * func_L14_003D2AC8 and func_L15_004E3BC8. Everywhere else vu0_call_c60,
 * whose comment has the cost of "j".
 * SN 2.95.3, tested 2026-12-24 in func_L01_0049B660 (1092 bytes), differing
 * bytes: this macro 0, vu0_call_c60 315.
 * func_L01_0049B660.
 *
 * vu0_call_c78_lo(angle, vf15): vu0_call_c78 for a function with no variable
 * for ACC: it clobbers LO, like vu0_call_c60 and vu0_call_c88. In
 * func_L01_00443848 (556 bytes) nothing sets ACC in front of the call: with
 * vu0_call_c78 it is 560 bytes long (an mtlo) or does not compile; in
 * func_L01_00569CB0 this macro has 16 words wrong.
 * func_L01_00443848.
 */
#define vu0_call_c60_vf(angle, vf15)                                        \
    __extension__({                                                         \
        vu0_q lanes_;                                                       \
        __asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle));                 \
        __asm__("qmtc2.ni %1, $vf15" : "=j"(vf15) : "r"(lanes_) : "vf15");  \
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15"                        \
                : "=r"(lanes_) : "j"(vf15) : "vf15", "lo");                 \
        lanes_;                                                             \
    })

#define vu0_call_c78_lo(angle, vf15)                                        \
    __extension__({                                                         \
        vu0_q word_;                                                        \
        __asm__("mfc1 %0, %1" : "=r"(word_) : "f"(angle));                  \
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(word_) : "vf15");   \
        __asm__("vcallms 0xC78\n\tqmfc2.i %0, $vf15"                        \
                : "=r"(word_) : "h"(vf15) : "vf15", "lo");                  \
        word_;                                                              \
    })

/*
 * vu0_turn_clear(v, x, y, z, acc): v by three rows with v's own w kept:
 * vu0_turn_acc where ACC is first cleared in all four lanes and the three
 * products are summed in xyz only (vsuba.xyzw ACC, vf0, vf0; vmaddax.xyz;
 * vmadday.xyz; vmaddaz.xyz; vmaddw.xyzw r, vf0, v). acc is an s32 of the
 * caller, one for all rows of a matrix, as in vu0_turn_acc: it stands for
 * ACC, so that the rows never mix; no code comes from it.
 *
 * US listings (each function name once): `vsuba.xyzw ACC, vf0, vf0` with
 * vmaddax.xyz behind it: four rows each in func_L01_00440260,
 * func_L01_00472338, func_0046C880 and func_L10_004D4CF0.
 *
 * SN 2.95.3, tested 2026-12-24 in func_L01_00440260 (1384 bytes), the same C
 * with only this body changed; words that differ, or the size it gives:
 *   this helper                              0
 *   the result as "=j"                      46
 *   an acc of its own for each row        1504
 *   vu0_turn                              1456
 * func_L01_00440260, func_L01_00472338.
 */
#define vu0_turn_clear(v, x, y, z, acc)                                       \
    __extension__({                                                           \
        vu0_q v_ = (v), r_;                                                   \
        __asm__("vsuba.xyzw ACC, $vf0, $vf0" : "=l"(acc));                    \
        __asm__("vmaddax.xyz ACC, %1, %2x" : "+l"(acc) : "j"(x), "j"(v_));    \
        __asm__("vmadday.xyz ACC, %1, %2y" : "+l"(acc) : "j"(y), "j"(v_));    \
        __asm__("vmaddaz.xyz ACC, %1, %2z" : "+l"(acc) : "j"(z), "j"(v_));    \
        __asm__("vmaddw.xyzw %0, $vf0, %1w" : "=&j"(r_) : "j"(v_), "l"(acc)); \
        r_;                                                                   \
    })

/*
 * vu0_float_here(value): vu0_float_x as a macro, for a float that goes to the vector unit several times in a row. Every asm
 * of vu0_float_x stands on the same source line, so cse joins two of them with the same operand; as a macro each use has the
 * line of its caller and stays, as on the disc (`mfc1 a; daddu b, a; daddu c, a`, or a second `mfc1` of the same register).
 *
 * US listings (main and levels, each function name once), a float whose mfc1 is copied by daddu again without a branch or
 * a call between: 39 repeats in 26 functions, 5 of them in func_L00_0059B800 and 4 in func_0043A558.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this macro changed:
 *                      func_L00_0059B800   func_0043A558
 *   this macro               0                  0
 *   vu0_float_x             size               size
 */
#define vu0_float_here(value)                                               \
    __extension__({                                                         \
        vu0_q x_;                                                           \
        __asm__("move %0, %1" : "=r"(x_) : "r"((f32)(value)));              \
        x_;                                                                 \
    })

/*
 * vu0_scale_here(v, scale): vu0_scale_xyz as a macro. GCC compares the source
 * line of an asm too, so an inline's product is shared by all its uses, and
 * this one is made again at every line, with a load of v of its own.
 *
 * US listings (each function name once), one vector loaded again and scaled
 * again by the same x lane in one block: 28 groups in 17 functions, up to six
 * products in func_00433F30.
 *
 * SN 2.95.3, func_L07_003CA740 (1864 bytes), tested 2026-12-24, four products
 * of one vector and one constant; cc1 text score, 27 = exact:
 *   this macro                                   27
 *   vu0_scale_xyz by a pointer                   92
 *   vu0_scale_lit(v, 5.5f)                      183
 * vu0_scale_xyz and vu0_scale_apart_xyz by value were tried at an earlier
 * stage only (both 276, a macro 190 there).
 * func_L07_003CA740.
 */
#define vu0_scale_here(v, scale)                                            \
    __extension__({                                                         \
        vu0_q v_ = (v);                                                     \
        __asm__("vmulx.xyz %0, %0, %1x" : "+j"(v_) : "j"(scale));           \
        v_;                                                                 \
    })

/*
 * vu0_turn_self_xyz(v, m): v turned by the three rows of m, in v itself, so
 * that its w stays (the radius of a sphere).
 * US listings (each function name once): vmaddz.xyz rX, rY, rXz at 83 sites
 * in 28 functions. vu0_turn_xyz and vu0_turn_self have other instructions
 * (a vmove.w in front, or a fourth step).
 *
 * vu0_add(a, b), vu0_sub(a, b): the sum and the difference in all four
 * lanes. vadd.xyzw / vsub.xyzw with a first operand other than vf0 at 152
 * sites in 40 functions.
 *
 * SN 2.95.3, tested 2026-12-24.
 * func_0046F530 (384 bytes, all three).
 */
static __inline__ vu0_q vu0_turn_self_xyz(vu0_q v, const vu0_q *m) {
    s32 acc;
    __asm__("vmulax.xyz ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyz ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
    __asm__("vmaddz.xyz %0, %2, %0z" : "+j"(v) : "l"(acc), "j"(m[2]));
    return v;
}

static __inline__ vu0_q vu0_add(vu0_q a, vu0_q b) {
    __asm__("vadd.xyzw %0, %0, %1" : "+j"(a) : "j"(b));
    return a;
}
static __inline__ vu0_q vu0_sub(vu0_q a, vu0_q b) {
    __asm__("vsub.xyzw %0, %0, %1" : "+j"(a) : "j"(b));
    return a;
}

/*
 * vu0_max_x/_y/_z(v, x) and vu0_min_x/_y/_z(v, x): one lane of v kept above
 * or below the x lane of another vector, written back to v. GCC has no
 * instruction for one lane; vu0_min_w is the w lane's.
 * US listings (each function name once): vmaxx.z 48 sites in 37 functions,
 * vminix.z 25 in 21, vmaxx.x 15 in 13, .y 13 in 11, vminix.x 13 in 11, .y 13
 * in 11.
 * SN 2.95.3, tested 2026-12-24, the same C with only the constraint changed:
 *                          func_L00_0059B800   func_0043A558
 *   v tied ("+j")                  0                  0
 *   a result of its own     476 bytes for 516   476 bytes for 520
 * func_L00_0059B800, func_0043A558 (all six).
 */
static __inline__ vu0_q vu0_max_x(vu0_q v, vu0_q x) {
    __asm__("vmaxx.x %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q vu0_max_y(vu0_q v, vu0_q x) {
    __asm__("vmaxx.y %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q vu0_max_z(vu0_q v, vu0_q x) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q vu0_min_x(vu0_q v, vu0_q x) {
    __asm__("vminix.x %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q vu0_min_y(vu0_q v, vu0_q x) {
    __asm__("vminix.y %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q vu0_min_z(vu0_q v, vu0_q x) {
    __asm__("vminix.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/*
 * vu0_lerp_xy(a, b, t): vu0_lerp_xyz for x and y only: a moved part of the
 * way to b, z and w kept. One asm per instruction, for the same reason.
 *
 * US listings (each function name once): vaddax.xy, vmsubax.xy, vmaddx.xy in
 * two functions, func_L01_004F0140 and func_L01_004F52F0. GCC cannot emit
 * them from C.
 *
 * SN 2.95.3, func_L01_004F0140 (816 bytes), only this body changed:
 *   one asm per instruction (this)   0 bytes differ
 *   the three in one asm            31
 * func_L01_004F0140.
 */
static __inline__ vu0_q vu0_lerp_xy(vu0_q a, vu0_q b, vu0_q t) {
    s32 acc;

    __asm__("vaddax.xy ACC, %1, $vf0x" : "=l"(acc) : "j"(a));
    __asm__("vmsubax.xy ACC, %2, %3x" : "=l"(acc) : "0"(acc), "j"(a), "j"(t));
    __asm__("vmaddx.xy %0, %2, %3x" : "+j"(a) : "l"(acc), "j"(b), "j"(t));
    return a;
}

/*
 * vu0_cross_twice(first, second, a, b): a x b made twice over two copies of
 * b, with one vopmula: `vopmula ACC, a, b; vmove c, b; vopmsub c, c, a;
 * vopmsub b, b, a`. The game reads x from one and y from the other. The two
 * vopmsub stand on a source line each: GCC takes two asms of one line with
 * the same operands for one value and makes the product once.
 *
 * US listings (each function name once), two vopmsub.xyz behind one vopmula:
 * two functions, func_L01_004A9550 and func_L01_0049E420, one site each.
 * func_L01_0049E420 has another instruction between the two.
 *
 * SN 2.95.3, tested 2026-12-24 in func_L01_004A9550 (1092 bytes), the same C
 * with only this body changed; differing bytes:
 *   this helper                               0
 *   both vopmsub in one asm                  17
 *   vu0_cross_xyz twice                    1080 bytes long
 *   vu0_cross_onto on two copies           1080 bytes long
 *   vu0_cross_acc twice, one acc           the compiler fails (haifa-sched)
 * func_L01_004A9550.
 */
static __inline__ void vu0_cross_twice(vu0_q *first, vu0_q *second, vu0_q a, vu0_q b) {
    vu0_q r = b, s = b;
    s32 acc;
    __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
    __asm__("vopmsub.xyz %0, %0, %2" : "+j"(r) : "l"(acc), "j"(a));
    __asm__("vopmsub.xyz %0, %0, %2" : "+j"(s) : "l"(acc), "j"(a));
    *first = r;
    *second = s;
}

/*
 * vu0_turn4_self_acc(v, m, acc): vu0_turn4_self with the caller's variable for
 * ACC, as vu0_turn4_acc is to vu0_turn4, for a turn that stands next to
 * another one: with an acc of its own GCC overlaps the two and saves LO.
 *
 * US listings (each function name once): vmaddw.xyzw rX, rY, rXw ends 154
 * turns in 62 functions; 123 of them, in 41, have another ACC chain in the
 * same block.
 *
 * SN 2.95.3, tested 2026-12-24, func_L15_00501770 (900 bytes), the same C with
 * only the first turn changed: this helper 0; vu0_turn4_acc 14 words (its
 * vector in $vf2 where the disc has $vf1); vu0_turn4_self, own acc: size.
 * func_L15_00501770.
 */
static __inline__ vu0_q vu0_turn4_self_acc(vu0_q v, const vu0_q *m, s32 *acc) {
    __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(*acc) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(*acc) : "0"(*acc), "j"(m[1]), "j"(v));
    __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(*acc) : "0"(*acc), "j"(m[2]), "j"(v));
    __asm__("vmaddw.xyzw %0, %2, %0w" : "+j"(v) : "l"(*acc), "j"(m[3]));
    return v;
}

/*
 * vu0_call_c60, further note. The vcallms writes vf15 as well as it reads it:
 * the program leaves its result there and the angle is gone. As an input
 * only, the first scheduler counts the call as one that frees a register and
 * takes it too early. SN 2.95.3, tested 2026-12-24, differing bytes with vf15
 * as an output too, and as an input only:
 *   func_L01_00550260 (492)   0   46      func_L01_004D6530 (796)   0  289
 *   func_L05_004DECF8 (796)   0  289      func_L01_00599C28 (872)  12  174
 * All 241 matched files with a call of 0xC60 compile to the same text.
 */

/*
 * vu0_read_y(v), vu0_read_z(v): a lane of a vector register as a float, moved
 * to the x lane first: `vaddy.x / vaddz.x t, vf0, v; qmfc2 r, t; mtc1 r, f`.
 * The twins of vu0_read_x.
 *
 * US listings (each function name once), the three instructions in a row at
 * every site: z at 6 sites in func_L01_00517990, func_L01_0052BE58 and
 * func_L05_004D6078, y at 4 sites in func_L01_00517990, func_L01_0052BC30 and
 * func_L01_0052C1D8.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only this body changed;
 * differing bytes:
 *                                        func_L01_00517990  func_L05_004D6078
 *   this helper                                          0                  0
 *   vaddz.x in an asm of its own,
 *   then vu0_read_x                      vaddz before li.s                 13
 */
static __inline__ f32 vu0_read_y(vu0_q v) {
    f32 y;
    vu0_q lane, bits;
    __asm__("vaddy.x %1, $vf0, %3y\n\tqmfc2 %2, %1\n\tmtc1 %2, %0" : "=f"(y), "=&j"(lane), "=&r"(bits) : "j"(v));
    return y;
}

static __inline__ f32 vu0_read_z(vu0_q v) {
    f32 z;
    vu0_q lane, bits;
    __asm__("vaddz.x %1, $vf0, %3z\n\tqmfc2 %2, %1\n\tmtc1 %2, %0" : "=f"(z), "=&j"(lane), "=&r"(bits) : "j"(v));
    return z;
}

/*
 * vu0_resize_copy_own(v, length): vu0_resize_copy whose sum is made in the
 * variable of its ones (vu0_sum_own_ones), as vu0_resize_own_ones does it for a
 * vector in memory. For a resize in a loop of a vector just computed: the
 * ones are made again on each pass (`vmaxw vf2` .. `vmaddz.x vf2, vf2, vf1z`),
 * and the difference stays in the register it is computed in, copied once
 * for the squares and once for the result.
 *
 * US listings (each function name once), resizes with a length whose sum lands in the
 * register of the ones and whose vector is copied twice from one register: 241 sites in
 * 198 functions. That counts the form of the disc, which vu0_resize_copy also gives
 * outside a loop; only the function below was tested.
 *
 * SN 2.95.3, tested 2026-12-24 in func_L01_0046D138 (1972 bytes), only the
 * resize changed: this 0 instructions different; vu0_resize_own_ones(&v) one
 * vmove more and two other registers all along (1976 bytes); vu0_resize_copy and
 * vu0_resize_at lift the ones out of the loop into a spill slot (frame 16 bytes larger).
 */
static __inline__ vu0_q vu0_resize_copy_own(f32 length, vu0_q v) {
    vu0_q r, sum;
    vu0_q saved[2];
    s32 bits, q;

    vu0_resize_copy_begin(v, length, vu0_sum_own_ones(vu0_mul(r, r)), r, sum, q);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/*
 * vu0_sqrt_ones(sum): vu0_sqrt with the root written into the x lane
 * of a fresh (1, 1, 1, 1): `vsqrt; sqc2; vwaitq; vmaxw.xyzw vfN, $vf0, $vf0w; ..
 * vaddq.x vfN, $vf0, Q`. The ones are made after the vwaitq; made in front of
 * it they are the ones of the sum, and the root needs a vmove. saved is the
 * helper's own: handed in by the caller, the store goes through a register.
 *
 * US listings (each function name once): 42 functions where a vmaxw.xyzw of the
 * root's own register stands between vwaitq and vaddq.x. That counts the form of
 * the disc, where a spilled ones in the same register looks the same; only the
 * function below was tested.
 *
 * SN 2.95.3, tested 2026-12-24 in func_L00_0058A8A0 (1548 bytes, the root goes to
 * vu0_store_x), only this root changed; differing bytes:
 *   this helper                              0
 *   vu0_sqrt                                55
 *   vu0_sqrt_into(sum, saved, squares)      32
 *   vu0_sqrt_into(sum, saved, vu0_ones()) size (4 more)
 * func_L00_0058A8A0.
 */
static __inline__ vu0_q vu0_sqrt_ones(vu0_q sum) {
    vu0_q saved[2];
    vu0_q root;
    s32 q;

    saved[0] = sum; __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum));
    __asm__("vwaitq" : : "h"(q));
    root = vu0_ones();
    __asm__("vaddq.x %0, $vf0, Q" : "+j"(root) : "h"(q));
    saved[1] = root;
    return root;
}

/*
 * vu0_load_pair, further note: the high word is "m#X". With "m" a literal goes
 * to the constant pool at once as a bare symbol; when the low word lies in the
 * frame, the whole asm is checked again and cc1 fails (function.c:3908). "X"
 * keeps the literal in the asm until reload, which puts it into the pool and
 * loads its address. func_L01_00408260 (1624 bytes): exact, before that no code.
 *
 * vu0_w_float, further note: the scratch is an early clobber. As a plain
 * output it could take the register that still holds the float, and the mfc1
 * for the w lane was dropped. func_L01_0046DBB0 (1036 bytes): exact, before that
 * 4 bytes short.
 *
 * SN 2.95.3, tested 2026-12-24: all 109 files with a use of either one compile
 * to the same object before and after both changes.
 */

/*
 * vu0_quat_rows_apart(rows, q, state, acc): vu0_quat_rows whose stores do not
 * name the row before, so that their order is free: the disc of the three
 * functions below stores vf27, vf29, vf28. It cannot replace vu0_quat_rows:
 * func_0043E918, func_0043EA08, func_L00_005A1188 and func_L00_005A1278 have
 * 10 words each that differ with it.
 * vu0_quat_turn_first(v, first, state, acc): vu0_quat_turn_row whose first row
 * is a vector loaded from memory (first = rows[0]), the others still in vf28
 * and vf29.
 * vu0_quat_from_to(from, to): the quaternion that turns one direction into
 * another. As vu0_quat_between, but without neg.s, with the lanes read as
 * floats and W set by vmove.w.
 *
 * US listings (each function name once): the rows stored 27, 29, 28 and the
 * first one loaded again for the turn: three functions. The order 27, 29, 28
 * also in func_0045A7F0. vopmula, vadday, vmaddz, vcallms 0xC60, vopmsub in
 * this order: these three and func_004EA8D0.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with one part changed; words that
 * differ, or the length:
 *   A func_00422320 (1760), B func_L01_00433FF0 (1996), C func_L01_00481868 (1596)
 *                                                    A     B     C
 *   these helpers                                    0     0     0
 *   vu0_quat_rows, the stores chained                2     2     2
 *   vu0_quat_turn_row (first row from vf27)       1756  1992  1592
 *   vu0_turn_row, three rows from memory          1768  2004  1604
 *   vu0_cross_xyz, vu0_sum_lo_xyz, vu0_call_c60   1776  2012  1612
 *   vu0_call_c60 for vu0_c60_acc                    10    30    22
 *   vu0_lanes_xy for the two lanes                1768  2004  1604
 */
/* The matrix of the quaternion q: stored to rows and left in vf27, vf28 and vf29, for which state stands. */
#define vu0_quat_rows_apart(rows, q, state, acc)                                                 \
    {                                                                                  \
        s32 in_;                                                                       \
        __asm__("vmove.xyzw $vf15, %1" : "=h"(in_) : "j"(q) : "vf15");                 \
        __asm__("vcallms 0xD28\n\tvnop"                                                \
                : "=h"(state), "=l"(acc) : "0"(in_) : "vf27", "vf28", "vf29");         \
        __asm__("sqc2 $vf27, %0" : "=m"((rows)[0]) : "h"(state));                      \
        __asm__("sqc2 $vf28, %0" : "=m"((rows)[1]) : "h"(state));                      \
        __asm__("sqc2 $vf29, %0" : "=m"((rows)[2]) : "h"(state));                      \
    }

/* v turned by the matrix of vu0_quat_rows_apart: the first row comes from memory, the others are still in vf28 and vf29. */
#define vu0_quat_turn_first(v, first, state, acc)                                          \
    __extension__({                                                                    \
        vu0_q r_, v_ = (v);                                                            \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(first), "j"(v_));          \
        __asm__("vmadday.xyzw ACC, $vf28, %2y"                                         \
                : "=l"(acc) : "0"(acc), "j"(v_), "h"(state));                           \
        __asm__("vmaddz.xyzw %0, $vf29, %2z"                                           \
                : "=&j"(r_) : "l"(acc), "j"(v_), "h"(state));                            \
        r_;                                                                            \
    })

/* The lane x of a sum, which is stored on the way. */
static __inline__ f32 vu0_stored_x(vu0_q sum) {
    vu0_q saved[1];

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The quaternion of a turn around axis; lanes has the sine and the cosine of half the angle. */
static __inline__ vu0_q vu0_quat_lanes(vu0_q axis, vu0_q lanes) {
    f32 pair[2];
    f32 sine, cosine;

    sine = vec_x(lanes);
    __asm__("prot3w %0, %1" : "=r"(lanes) : "r"(lanes));
    cosine = vec_x(lanes);
    pair[0] = sine;
    pair[1] = cosine;
    axis = vu0_scale_xyz(axis, vu0_float_x(sine));
    return vu0_set_w(axis, vu0_w_float(cosine));
}

/* The quaternion that turns from into to, both of length 1. The sum and the program write ACC between the two halves
   of the cross product, as on the disc. */
static __inline__ vu0_q vu0_quat_from_to(vu0_q from, vu0_q to) {
    vu0_q product, sum, lanes;
    s32 vf15, acc;

    product = vu0_mul(from, to);
    __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(to), "j"(from));
    sum = vu0_sum_after(product, vu0_ones(), acc);
    lanes = vu0_c60_acc(vu0_stored_x(sum) * 0.5f, vf15, acc);
    __asm__("vopmsub.xyz %0, %0, %1" : "+j"(from) : "j"(to), "l"(acc));
    return vu0_quat_lanes(from, lanes);
}

/*
 * vu0_resize_copy_apart_in(v, length, saved): vu0_resize_copy_in with qmtc2
 * and vrsqrt on a source line of their own (@divpad gives the two nops) and
 * with a register for Q. The vector is copied, the copy is squared, and the
 * taken arm copies the vector again.
 * US listings (each function name once), vrsqrt with a length whose taken arm
 * copies the vector into the register that was squared: 964 sites in 483
 * functions have the nop in front of vrsqrt, 25 sites in 21 do not.
 * SN 2.95.3, tested 2026-12-24, the second resize of func_L01_004B38F8 (776
 * bytes), differing bytes with only this body changed:
 *   this helper                               0
 *   this body, the product of v itself        0
 *   the zero arm as "=j"(r)                   size (768)
 *   vu0_resize_in, _open_in, _copy_in         size (768)
 * func_L01_004B38F8.
 */
static __inline__ vu0_q vu0_resize_copy_apart_in(vu0_q v, f32 length, vu0_q *saved) {
    vu0_q r, product, weight, sum, scale;
    s32 bits, word, acc, q;

    weight = vu0_ones();
    r = v;
    product = vu0_mul(r, r);
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r), "=h"(q) : "0"(v), "h"(q));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/*
 * vu0_lane_z, further note: its scratch is a quadword, as in vu0_read_x and
 * vu0_lane_w. The allocator ranks a register by its size too: a quadword takes
 * its register before the other values of the block, an s32 after them.
 * SN 2.95.3, tested 2026-12-24, func_L02_0047E110 (1952 bytes, nine uses),
 * differing words: quadword 0, s32 6. All landed users compile to the same
 * object with both.
 */

/*
 * vu0_load_z, further note: the outputs stand in the order in which they are
 * written, z_ first, as in vu0_pair_const. The register of the first output is
 * chosen first. SN 2.95.3, tested 2026-12-24, func_L01_003CEC68 (2176 bytes,
 * `lw $a2; pextlw $v1, $0, $a2`): exact, with pair_ first 4 instructions have
 * other registers. The other users compile to the same objects with both.
 *
 * vu0_copy_x(v, x), vu0_copy_y(v, y): the partners of vu0_copy_z. US listings:
 * vmove.x in 7 files, vmove.y in 7. func_L01_0046B7D8.
 */
static __inline__ vu0_q vu0_copy_x(vu0_q v, vu0_q x) {
    __asm__("vmove.x %0, %1" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q vu0_copy_y(vu0_q v, vu0_q y) {
    __asm__("vmove.y %0, %1" : "+j"(v) : "j"(y));
    return v;
}

/*
 * vu0_store_here(dst, v): vu0_store_x as a macro, for a local. vu0_store_x takes
 * the address of the local, and gcse gives that address to the next call as
 * well: `addiu a0, sp, K` in front of the store, although a branch lies
 * between. The disc makes it in the slot of the call, behind the branch.
 *
 * SN 2.95.3, func_004828B0 (2688 bytes), tested 2026-12-24, the same C with
 * only this store changed; differing words, "size" where the length differs:
 *   this macro                            0
 *   this macro with a scratch output      4
 *   vu0_store_x(&speed, ..)               size (+4)
 *   *(s32 *)&speed = (s32)root            size (+8)
 */
#define vu0_store_here(dst, v)                                              \
    __extension__({ __asm__("sw %1, %0" : "=m"(dst) : "r"(v)); })

/*
 * vu0_normalize_in(unit, saved): vu0_normalize with the two slots of the
 * caller, saved[0] for the sum and saved[1] for the cleared vector. The ones of
 * the sum are made here, so that cse does not join them with a vu0_ones of the
 * caller: the disc has both, one moved out of the loop, one in front of the
 * test.
 *
 * SN 2.95.3, func_L01_0050EA18 (916 bytes), tested 2026-12-24, the same C with
 * only this call changed; points of the text score, 0 = exact, "size" where the
 * length differs:
 *   this helper                                          0
 *   vu0_finish_unit_direction(unit, saved, &saved[1])    6
 *   vu0_normalize_xyz                                  109
 *   vu0_normalize_sum                                 size
 */
static __inline__ void vu0_normalize_in(vu0_q *unit, vu0_q *saved) {
    vu0_q ones, sum;
    s32 bits, acc, q;

    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(ones));
    sum = vu0_sum_acc(vu0_mul(*unit, *unit), ones, acc);
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        vu0_q r;

        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
        *unit = r;
    } else {
        vu0_q zero;

        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        *unit = saved[1] = zero;
    }
}

/*
 * vu0_turn_xyz_acc(v, m, acc): vu0_turn_xyz with the caller's ACC variable, as
 * vu0_turn_acc is to vu0_turn, for two turns in a row that never mix. With a
 * variable for each, GCC overlaps them and saves LO (mflo, mtlo).
 *
 * US listings (each function name once): vmulax.xyz to vmaddz.xyz at 181 sites
 * in 68 functions, 37 of them with two or more.
 *
 * SN 2.95.3, func_L01_00417EF0 (600 bytes), tested 2026-12-24, the same C with
 * only the turns changed; size in bytes:
 *   this macro, both uses on one source line   600 (exact)
 *   this macro, two lines                      608 (both vmove.w leave the loop)
 *   an inline with s32 *acc                    616 (mflo, mtlo)
 *   vu0_turn_xyz twice                         616
 */
#define vu0_turn_xyz_acc(v, m, acc)                                                             \
    __extension__({                                                                             \
        vu0_q v_ = (v), r_;                                                                     \
        const vu0_q *m_ = (m);                                                                  \
        __asm__("vmove.w %0, $vf0" : "=j"(r_));                                                 \
        __asm__("vmulax.xyz ACC, %1, %2x" : "=l"(acc) : "j"(m_[0]), "j"(v_));                    \
        __asm__("vmadday.xyz ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m_[1]), "j"(v_));         \
        __asm__("vmaddz.xyz %0, %2, %3z" : "=j"(r_) : "l"(acc), "j"(m_[2]), "j"(v_), "0"(r_));   \
        r_;                                                                                     \
    })

/*
 * vec_w_r(v): vec_w with the result in a general register: pcpyud, prot3w,
 * then `daddu r, r, $zero` in place of the mtc1.
 *
 * US listings (each function name once, frontbin copies left out): 9 sites
 * in 7 functions: func_0043C838, func_0043E500, func_0043F680 (2),
 * func_0043F8B8, func_0045BFA0 (2), func_0045C3A0, func_L01_003D7900.
 *
 * SN 2.95.3, func_0043C838 (852 bytes), tested 2026-12-24, the same C with only
 * this read changed; points of the text score, 0 = exact:
 *   this helper, then vu0_w_float               0
 *   move, then dsll32, behind vec_w_word        8
 *   vec_w_word, then vu0_w_float             size (no daddu)
 */
static __inline__ f32 vec_w_r(vu0_q v) {
    vu0_q upper, bits;
    f32 w;

    __asm__("pcpyud %1, %3, %3\n\tprot3w %0, %1\n\tmove %2, %0" : "=&r"(bits), "=r"(upper), "=r"(w) : "r"(v));
    return w;
}

/*
 * vu0_quad_z(v): z of a vector in a general register, `pexew t, v; mtc1 t, f`,
 * where vec_z has pextuw. The scratch output does nothing, as in vu0_z_float:
 * no instruction names it, and it is here because retail leaves a free register
 * out in front of the temporary.
 *
 * US listings (each function name once): pexew before mtc1 at 5 sites in 4
 * functions, all adjacent, and all 5 leave a register out: func_L01_004C49D0
 * ($a0, $v1 skipped), func_L01_00504A48 and func_L15_00501440 ($v1, $v0
 * skipped), func_L05_004D6078 (two).
 *
 * SN 2.95.3, func_L05_004D6078 (1336 bytes), tested 2026-12-24, differing
 * bytes: this helper 0, the scratches as s32 0, without the spare one 10.
 */
static __inline__ f32 vu0_quad_z(vu0_q v) {
    f32 r;
    vu0_q spare, t;

    __asm__("pexew %1, %3\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t), "=&r"(spare) : "r"(v));
    return r;
}

/*
 * vu0_resize_own(v, length): vu0_resize_in with a slot of its own, and with the
 * store and the qmfc2 behind the root on source lines of their own. qmtc2, copy
 * and vrsqrt stay on one line, since ps2eeas puts two nops before a vrsqrt that
 * starts a line.
 *
 * US listings (each function name once): 183 roots of a length in 122 functions
 * have fewer than two nops in front of them, so they do not start a line.
 *
 * SN 2.95.3, func_004FE4E8 (852 bytes, two uses, one with no nops and one with
 * two), tested 2026-12-24, the same C with only this body changed;
 * differing bytes, "size" where the length differs (the two others with a slot
 * of the caller):
 *   this helper              0
 *   vu0_resize_in          184
 *   vu0_resize_open_in    size (868)
 */
static __inline__ vu0_q vu0_resize_own(vu0_q v, f32 length) {
    vu0_q out, r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits, word, acc, q;

    weight = vu0_ones();
    product = vu0_mul(v, v);
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); r = v; __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r), "h"(q));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(v));
    }
    return out;
}

/*
 * vu0_quat_row_by(row, x, y, z, state, acc): vu0_quat_turn_row turns a vector by
 * the rows that the 0xD28 program left in vf27 to vf29. This is the other
 * product: one of those rows (row = 27, 28 or 29), still in its register, is the
 * vector, and x, y, z are the rows of the matrix: m = Q * m in place of m * Q.
 * state and acc as there; state is the output of the vcallms.
 *
 * US listings (each function name once): vcallms 0xD28 and then vmulax by
 * $vf27x: func_L01_004992C0, func_00450220.
 * SN 2.95.3, tested 2026-12-24: func_L01_004992C0 (1772 bytes) is exact.
 */
#define vu0_quat_row_by(row, x, y, z, state, acc)                                                     \
    __extension__({                                                                                   \
        vu0_q r_;                                                                                     \
        __asm__("vmulax.xyzw ACC, %1, $vf" #row "x" : "=l"(acc) : "j"(x), "h"(state));                \
        __asm__("vmadday.xyzw ACC, %2, $vf" #row "y" : "=l"(acc) : "0"(acc), "j"(y), "h"(state));     \
        __asm__("vmaddz.xyzw %0, %2, $vf" #row "z" : "=j"(r_) : "l"(acc), "j"(z), "h"(state));        \
        r_;                                                                                           \
    })

/*
 * vu0_root_into(sum, squares): vu0_sqrt_into without its two stores, for a
 * function that keeps saved[2] itself at the bottom of its frame. There saved as
 * an argument gets a register of its own (daddu v0, sp; sqc2 16(v0)), because
 * the address is the bare frame register; the disc stores to 0(sp) and 16(sp).
 * Use: saved[0] = sum = ..; saved[1] = root = vu0_root_into(sum, squares);
 *
 * US listings (each function name once): a root over its squares at 86 sites in
 * 68 functions, as vu0_length_x has them.
 * SN 2.95.3, func_0052F5E8 (3088 bytes), tested 2026-12-24, the same C with only this
 * step changed:
 *   this helper                               0
 *   vu0_sqrt_into(sum, saved, squares)        size
 *   vu0_sqrt_slot_into(sum, saved, squares)   size
 */
static __inline__ vu0_q vu0_root_into(vu0_q sum, vu0_q squares) {
    vu0_q root;
    s32 q;
    __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); __asm__("vwaitq" : : "h"(q)); __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "0"(squares), "h"(q));
    return root;
}

/*
 * vu0_resize_at_open_in(v, length, saved): a vector in memory at a new length. The vector is copied, the copy is
 * squared, and the squared length is stored to saved[0] BEFORE the root is started; the taken arm copies the vector
 * again. vu0_resize_open_in squares the vector itself, vu0_resize_copy_apart_in stores the sum after the root.
 * US listings (each function name once): copy squared and the sum stored right before vrsqrt at 172 sites in 144
 * functions.
 * SN 2.95.3, tested 2026-12-24 in func_L01_0052BE58 (896 bytes), differing bytes or registers:
 *   this helper                                     0
 *   the vector by value                            11
 *   vu0_resize_copy_apart_in, _open_in, _in, _at   order or registers wrong
 *   out = r in place of vu0_copy(r)                size (one vmove less)
 * func_L01_0052BE58.
 */
static __inline__ vu0_q vu0_resize_at_open_in(const vu0_q *v, f32 length, vu0_q *saved) {
    vu0_q out, r, product, weight, sum, scale;
    s32 bits, word, acc, q;

    weight = vu0_ones();
    r = *v;
    out = vu0_copy(r);
    product = vu0_mul(out, out);
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
    saved[0] = sum;
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r), "h"(q));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

/*
 * vu0_c60_apart_vf(angle, vf15): vu0_c60_apart with vf15 a vu0_q in a VF register, as in vu0_call_c60_vf, so that a
 * div whose mfhi stands behind the call keeps HI. The angle's word has a register of its own; vu0_call_c60_vf shares
 * it with the result. US listings (each function name once): one div; vcallms 0xC60; mfhi, func_L01_0052EBD0.
 * SN 2.95.3, tested 2026-12-24 in func_L01_0052EBD0 (944 bytes):
 *   this helper        0
 *   vu0_c60_apart      mfhi and the whole float chain in front of the call (24 instructions out of place)
 *   vu0_call_c60_vf    $v0/$v1/$a0/$a1 exchanged (10 words)
 * Not a new body for vu0_call_c60_vf: func_L14_003D2AC8 and func_L01_0046DBB0 (its users) no longer match with it.
 * func_L01_0052EBD0.
 */
#define vu0_c60_apart_vf(angle, vf15)                                            \
    __extension__({                                                          \
        vu0_q word_;                                                         \
        vu0_q lanes_;                                                        \
        __asm__("mfc1 %0, %1" : "=r"(word_) : "f"(angle));                   \
        __asm__("qmtc2.ni %1, $vf15" : "=j"(vf15) : "r"(word_) : "vf15");    \
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15"                         \
                : "=r"(lanes_) : "j"(vf15) : "vf15", "lo");                  \
        lanes_;                                                              \
    })

/*
 * vu0_low_word(v), vu0_times_q(v, state): the two steps of a resize behind
 * vu0_resize_start, for a resize that stands in the function itself, one step
 * per source line. vu0_resize_into is a macro on ONE line: with @divpad its
 * vrsqrt gets no nop and its qmfc2 goes into the slot of the branch, where the
 * disc has nop; nop; vrsqrt; qmfc2; beq; nop.
 *
 * US listings (each function name once): that row of six, for a root of a
 * length, at 37 sites in 28 functions.
 * SN 2.95.3, func_L01_004315D8 (1120 bytes), tested 2026-12-24, only the resize changed:
 *   these steps with vu0_clear_xyz     0
 *   vu0_resize_into                 size (16 bytes short)
 *   vu0_resize_copy                   49 lines of the text
 */
static __inline__ s32 vu0_low_word(vu0_q v) {
    s32 word;
    __asm__("qmfc2.ni %0, %1" : "=r"(word) : "j"(v));
    return word;
}

static __inline__ vu0_q vu0_times_q(vu0_q v, s32 state) {
    vu0_q r;
    __asm__("vwaitq" : : "h"(state));
    __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    return r;
}

/*
 * vu0_resize_word_by(v, length, ones): vu0_resize_by for a loop. The word of the
 * length is a quadword (the disc saves its register with sq) and its qmtc2
 * stands right before the vrsqrt, so that loop.c moves the mfc1 out of the loop
 * and leaves the qmtc2 in it.
 *
 * US listings (each function name once): the qmtc2 of a length from a saved
 * register at 4 sites in 3 functions: func_L01_00441AB0, func_L01_004F4CB0,
 * func_L15_004DD658.
 * SN 2.95.3, func_L01_004F4CB0 (1596 bytes), tested 2026-12-24, points of the text
 * score, 48 = exact but for slots:
 *   this helper                             78 (exact at the final path)
 *   the word as an s32                     131
 *   vu0_resize_by                          199
 *   vu0_resize_by with ones by address     183
 */
static __inline__ vu0_q vu0_resize_word_by(const vu0_q *v, f32 length, const vu0_q *ones) {
    vu0_q out, r, sum, scale, word;
    vu0_q saved[2];
    s32 bits, q;

    r = *v; __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length)); out = r; sum = vu0_sum_lo_xyz(vu0_mul(out, out), *ones); __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word)); __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

/*
 * vu0_scale_x(v, s), vu0_scale_y(v, s): one lane times the x lane of s, in v's
 * own register. US listings (each function name once): vmulx.x at 21 sites in 15
 * functions, vmulx.y at 22 in 20. func_L01_00500EE0.
 */
static __inline__ vu0_q vu0_scale_x(vu0_q v, vu0_q s) {
    __asm__("vmulx.x %0, %0, %1x" : "+j"(v) : "j"(s));
    return v;
}

static __inline__ vu0_q vu0_scale_y(vu0_q v, vu0_q s) {
    __asm__("vmulx.y %0, %0, %1x" : "+j"(v) : "j"(s));
    return v;
}

/*
 * vu0_turn_xyz_onto(r, v, m), vu0_w_axis(): vu0_turn_xyz with its vmove.w apart:
 * r = vu0_w_axis(); .. r = vu0_turn_xyz_onto(r, v, m);. w stays that of r.
 * vu0_w_axis is a macro, because cse joins two calls of an inline.
 *
 * US listings (each function name once): vmove.w from vf0 into the register of a
 * later vmaddz.xyz at 46 sites, at 41 of them, in 21 functions, more than four
 * instructions in front of it.
 * SN 2.95.3, tested 2026-12-24: func_L01_00500EE0 (404 bytes) is exact.
 */
#define vu0_w_axis()                                                        \
    __extension__({                                                         \
        vu0_q r_;                                                           \
        __asm__("vmove.w %0, $vf0" : "=j"(r_));                             \
        r_;                                                                 \
    })

static __inline__ vu0_q vu0_turn_xyz_onto(vu0_q r, vu0_q v, const vu0_q *m) {
    s32 acc;

    __asm__("vmulax.xyz ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyz ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
    __asm__("vmaddz.xyz %0, %2, %3z" : "=j"(r) : "l"(acc), "j"(m[2]), "j"(v), "0"(r));
    return r;
}

/*
 * vu0_lane_y_plain(v): the y lane by lwc1, as vu0_lane_y, without its scratch
 * register; the partner of vu0_lane_z_plain. US listings (each function name
 * once): the y word of a stack vector read by lwc1 at 102 sites in 58 functions;
 * which of them leave a register out was not counted.
 * SN 2.95.3, func_L01_00500EE0 (404 bytes), tested 2026-12-24, points of the text
 * score:
 *   this helper        0
 *   vu0_lane_y        33
 *   vu0_lane_y_fp    101
 */
static __inline__ f32 vu0_lane_y_plain(vu0_q v) {
    f32 r;

    __asm__("lwc1 %0, 4+%1" : "=f"(r) : "m*r"(v));
    return r;
}

/*
 * vu0_normalize_apart(unit, saved, cleared): vu0_normalize with the caller's
 * slot for the sum and, as a pointer of its own, the slot of the cleared
 * vector. With saved[1] in place of cleared, a helper that hands its caller's
 * slots down stores through a register (`sqc2 vf1, 0x10(a0)`); with the second
 * pointer the store is `sqc2 vf1, 0x30(sp)`, as on the disc.
 *
 * US listings (each function name once): 585 normalizes store the sum and, 0x10
 * above it, the cleared vector; at 309 of them, in 157 functions, the two slots
 * do not lie at the bottom of the frame.
 *
 * SN 2.95.3, func_L10_003F2498 (1092 bytes), tested 2026-12-24, the same C with only this call
 * changed; points of the text score, 0 = exact:
 *   this helper                                   0
 *   vu0_normalize_xyz, vu0_begin_normalize with
 *     vu0_apply_unit_xyz                          6 (one store by register)
 *   vu0_finish_unit_direction                    27
 *   vu0_normalize_in(unit, saved)                56
 *   vu0_normalize (slots of its own)             72 (slots of the frame moved)
 */
static __inline__ void vu0_normalize_apart(vu0_q *unit, vu0_q *saved, vu0_q *cleared) {
    vu0_q sum;
    s32 bits, acc, q;

    sum = vu0_sum_acc(vu0_mul(*unit, *unit), vu0_ones(), acc);
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        vu0_q r;

        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
        *unit = r;
    } else {
        vu0_q zero;

        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        *unit = *cleared = zero;
    }
}

/*
 * vu0_read_w(v): the partner of vu0_read_y and vu0_read_z for the w lane: one asm of vaddw.x; qmfc2; mtc1.
 * US listings (each function name once): the three in a row at 2 sites in 2 functions.
 * SN 2.95.3, func_L01_003C8668 (1656 bytes), tested 2026-12-24, points of the text score, 0 = exact:
 *   this helper                                 0
 *   vaddw.x in an asm of its own, vu0_read_x   31 or more ($f0 and $f1 exchanged, the constant 1.0 behind the vaddw)
 */
static __inline__ f32 vu0_read_w(vu0_q v) {
    f32 w;
    vu0_q lane, bits;

    __asm__("vaddw.x %1, $vf0, %3w\n\tqmfc2 %2, %1\n\tmtc1 %2, %0" : "=f"(w), "=&j"(lane), "=&r"(bits) : "j"(v));
    return w;
}

/*
 * vu0_quad_floats_q(lo, hi): vu0_quad_floats whose first scratch output is a
 * quadword. No instruction names either scratch, as in vu0_xy_floats. The
 * compiler counts the register of the first one as 128 bits wide, so a saved
 * register that takes it is saved with sq, as on the disc (func_L02_004C9030:
 * `sq s0`, `ld s1`).
 *
 * US listings (each function name once): the high word moved first at 1006
 * pextlw of two mfc1, as for vu0_quad_floats; the saves do not show which.
 *
 * SN 2.95.3, func_L02_004C9030 (508 bytes), tested 2026-12-24, the same C with
 * only the two scratches changed; differing bytes:
 *   vu0_q a; s32 b (this helper)    0
 *   vu0_q a, b                      0
 *   s32 a; vu0_q b                  6
 *   s32 a, b (vu0_quad_floats)      6
 *   s64 a, b                        6
 *   vu0_quad_xy, vu0_xy_mixed      21
 * vu0_quad_floats itself changed this way: 15 of its 221 users compile to other
 * objects (box2), so this is a helper of its own.
 */
static __inline__ vu0_q vu0_quad_floats_q(f32 lo, f32 hi) {
    vu0_q pair;
    vu0_q a;
    s32 b;
    __asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo));
    return pair;
}

/*
 * vu0_scale_root2(quat): vu0_scale(quat, vu0_root2_x()) in one body, for the quaternion given to vu0_spin and vu0_spin_back.
 * In a loop the word (`lui; ori`) then has a life of 3 for loop.c, not 7: it stays in the loop in the first pass and is moved
 * in the second, behind the counters that strength reduction sets up.
 * US listings (each function name once): vsuby.w, the word and vmulx.xyzw in front of a vopmula at 170 sites in 98 functions;
 * in 7 of them the word is moved out of a loop and kept on the stack by sw (func_L01_00450900, func_L01_0048C618,
 * func_L01_0042C730, func_L01_0044A180, func_L05_004D1228, func_L15_004E0030, func_L41_00416380).
 * SN 2.95.3, tested 2026-12-24 in func_L15_004E0030 (2328 bytes), differing bytes: this helper 0;
 * vu0_scale(quat, vu0_root2_x()) 6 (three stores in front of the loop in another order).
 * The near misses of func_L01_0044A180, func_L01_00450900 and nine others have a local copy (root2_scaled, scale_root2).
 */
static __inline__ vu0_q vu0_scale_root2(vu0_q quat) {
    vu0_q root;
    s32 word;

    __asm__("lui %0, 0x3FB5" : "=r"(word));
    __asm__("ori %0, %0, 0x4F3" : "+r"(word));
    __asm__("qmtc2 %1, %0" : "=j"(root) : "r"(word));
    __asm__("vmulx.xyzw %0, %0, %1x" : "+j"(quat) : "j"(root));
    return quat;
}

/*
 * vu0_lerp_into(r, a, b, t): vu0_lerp_xyz whose result is a variable of the caller, so that the start point keeps its
 * own register: vaddax; vmsubax; vmove r, a; vmaddx r, b, t. A macro, because an inline's result is merged with a.
 * US listings (each function name once), lerps with that vmove in front of vmaddx: 6 sites in 6 functions
 * (func_00474818, func_L01_0046B1F0, func_L01_004778C8, func_L02_004C82E8, func_L05_004F3EC8, func_FB_004735D8);
 * 80 sites in 62 functions are without it.
 * SN 2.95.3, tested 2026-12-24 in func_L02_004C82E8 (1584 bytes), Mac score with only this expression changed:
 *   this macro                                              0
 *   vu0_lerp_xyz, vu0_lerp_acc, by value                   35
 *   the start point copied into r first, then either       35
 *   an inline that writes *r                               61
 * func_L02_004C82E8.
 */
#define vu0_lerp_into(r, a, b, t)                                                                \
    {                                                                                            \
        s32 acc_;                                                                                \
        vu0_q a_ = (a), b_ = (b), t_ = (t);                                                      \
        __asm__("vaddax.xyz ACC, %1, $vf0x" : "=l"(acc_) : "j"(a_));                             \
        __asm__("vmsubax.xyz ACC, %2, %3x" : "=l"(acc_) : "0"(acc_), "j"(a_), "j"(t_));          \
        __asm__("vmaddx.xyz %0, %2, %3x" : "=j"(r) : "l"(acc_), "j"(b_), "j"(t_), "0"(a_));      \
    }

/*
 * vu0_lane_at(p): a float of a vector in memory, read by its address, with the scratch register of vu0_lane_y / _z.
 * FAKEMATCH: no instruction names the scratch a; its register keeps the others where the disc has them.
 * For a lane whose whole vector is loaded right behind it: vu0_lane_z(v) and that load become one register in cse,
 * and the asm then gets the register ("lwc1 f, 8+$2", which does not assemble). The disc has both loads:
 *   func_L04_0049D5D8: lwc1 $f1, 0x258($s2); .. lq $v0, 0x250($s2)
 * SN 2.95.3, 2026-12-24, func_L04_0049D5D8 (1548 bytes): this helper 0 words differ; vu0_load_f 13 (s2 and s3 swapped);
 * vu0_lane_z, by value or by address, 6 spellings: does not assemble or 40 and more.
 * Used by: func_L04_0049D5D8.
 */
static __inline__ f32 vu0_lane_at(const f32 *p) {
    f32 r;
    s32 a;

    __asm__("lwc1 %0, %2" : "=f"(r), "=&r"(a) : "m"(*p));
    return r;
}

/*
 * vu0_root(sum): vu0_root_into without the tie to the squares: the root goes to a fresh vector, and the two stores are
 * the caller's own. For a sum that is stored to a slot of the calling block while the root is stored by vu0_stored_x.
 * SN 2.95.3, func_L01_004FFCC8 (2028 bytes, two uses), the same C with only this step changed; points of the listing:
 *   this helper                            0
 *   vu0_root_into(sum, sum)               23
 *   vu0_sqrt_fence_x(sum, slot)           24 (address of the slot in a register)
 *   vu0_sqrt_slot_x                       31
 *   vu0_sqrt_in_slot                      38
 *   vu0_sqrt(sum, saved)                  slots 0 and 0x10 cannot both be reached
 */
static __inline__ vu0_q vu0_root(vu0_q sum) {
    vu0_q root;
    s32 q;
    __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); __asm__("vwaitq" : : "h"(q)); __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "h"(q));
    return root;
}

/* vu0_turn_onto(v, m, origin): vu0_turn_point with the result in the origin's own register, as the
 * twin of vu0_turn_self. A macro: a store D[i] = vu0_turn_onto(..) then makes its address in front of the turn.
 * SN 2.95.3, tested 2026-12-24, func_L02_004CB7D0 (1896 bytes), the same C with only this changed:
 *   this macro                                          0
 *   vu0_turn_point in a statement expression            `vmaddw; addu` where the disc has `addu; vmaddw`, two sites
 *   an inline with "+j"(origin), without a statement expression   size
 */
#define vu0_turn_onto(v, m, origin)                                                             \
    __extension__({                                                                         \
        s32 acc_;                                                                           \
        const vu0_q *m_ = (m);                                                              \
        vu0_q v_ = (v), r_ = (origin);                                                      \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc_) : "j"(m_[0]), "j"(v_));             \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc_) : "0"(acc_), "j"(m_[1]), "j"(v_)); \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc_) : "0"(acc_), "j"(m_[2]), "j"(v_)); \
        __asm__("vmaddw.xyzw %0, %0, $vf0w" : "+j"(r_) : "l"(acc_));                        \
        r_;                                                                                 \
    })

/*
 * vu0_resize_start_acc(v, length, weight, r, nonzero, state, acc): vu0_resize_start with the caller's s32 acc, for a
 * resize followed by dot products and lengths (vu0_sum_after with the same acc), steps written out in the function.
 * vu0_wait_times_q(r, v, state): vwaitq; r = v; vmulq r, r, Q. state is read AND written by vmulq: with two sets of it
 * sched1 no longer moves vrsqrt in front of the parameter copies (birthing_insn_p wants REG_N_SETS == 1), and the
 * length's register, live longer, gets vf3 instead of vf1.
 *
 * SN 2.95.3, func_L01_005A30D8 (448 bytes), tested 2026-12-24, only the resize changed:
 *   these two, vu0_low_word, vu0_clear_xyz      0
 *   vmulq without state as an output            444 bytes
 *   a resize with an acc of its own             444 bytes
 *   the same steps in an inline, s32 *acc       452 bytes (mflo)
 */
#define vu0_resize_start_acc(v, length, weight, r, nonzero, state, acc)      \
    {                                                                         \
        vu0_q sum_, scale_;                                                   \
        vu0_q saved_[2];                                                      \
        s32 word_;                                                            \
        word_ = vu0_word(length);                                             \
        __asm__("qmtc2.ni %1, %0" : "=j"(scale_) : "r"(word_));               \
        r = v;                                                                \
        sum_ = vu0_sum_acc(vu0_mul(r, r), weight, acc);                       \
        __asm__("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(scale_), "j"(sum_)); \
        saved_[0] = sum_;                                                     \
        nonzero = vu0_low_word(sum_);                                         \
    }
#define vu0_wait_times_q(r, v, state)                                         \
    {                                                                         \
        __asm__("vwaitq" : : "h"(state));                                     \
        r = v;                                                                \
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "+h"(state));                \
    }

/*
 * vu0_root2_word(): the word of the root of 2 (`lui; ori`) as an s32 of the caller, and vu0_scale_by_word(quat, word): qmtc2 and
 * vmulx.xyzw with it, the second half of vu0_scale_root2. For a loop that sets the word apart from its use: a variable of the
 * loop's own block, declared behind the cleared vector of the quaternion and set in front of it, so that the two are moved out
 * of the loop as word, clear and spilled as clear, word.
 * US listings (each function name once): in 7 functions the word is moved out of a loop and kept on the stack by sw (see
 * vu0_scale_root2).
 * SN 2.95.3, tested 2026-12-24 in func_L01_00450900 (1316 bytes), Mac score: this pair 0, vu0_scale_root2 in its place 25,
 * vu0_scale(quat, vu0_root2_x()) 236.
 */
static __inline__ s32 vu0_root2_word(void) {
    s32 word;

    __asm__("lui %0, 0x3FB5" : "=r"(word));
    __asm__("ori %0, %0, 0x4F3" : "+r"(word));
    return word;
}

static __inline__ vu0_q vu0_scale_by_word(vu0_q quat, s32 word) {
    vu0_q root;

    __asm__("qmtc2 %1, %0" : "=j"(root) : "r"(word));
    __asm__("vmulx.xyzw %0, %0, %1x" : "+j"(quat) : "j"(root));
    return quat;
}

/*
 * vu0_resize_apart(out, v, length): v scaled to a length and written straight to out, like vu0_resize_into; a
 * zero vector gives zero. The copy that is squared is made with vmove here
 * (vu0_copy), not in C: the taken arm goes on from that copy and the other one
 * from v itself, each into out. A macro, because its steps must stand on one
 * source line for the nops in front of vrsqrt.
 *
 * US listings (each function name once): a copy that is squared and scaled in
 * the taken arm, the vector itself in the other arm, the result in a third
 * register, at one site: func_L01_0044C7A8.
 *
 * SN 2.95.3, func_L01_0044C7A8 (1676 bytes), tested 2026-12-24, only the
 * resize changed; differing lines of the aligned listings:
 *   this macro                                   0
 *   copy_ = v_ in C                              6
 *   vmulq with q_ as a second output            10
 *   vrsqrt and vwaitq without q_                24
 *   vu0_resize_into                             10
 *   vu0_resize_at, vu0_resize_at_slot           61
 *   vu0_resize_copy                             51
 */
#define vu0_resize_apart(out, v, length)                                    \
    {                                                                       \
        vu0_q v_ = (v), weight_ = vu0_ones(), copy_, sum_, scale_;          \
        vu0_q saved_[2];                                                    \
        s32 bits_, word_, q_;                                               \
        word_ = vu0_word(length);                                           \
        __asm__("qmtc2.ni %1, %0" : "=j"(scale_) : "r"(word_));             \
        copy_ = vu0_copy(v_);                                               \
        sum_ = vu0_sum_lo_xyz(vu0_mul(copy_, copy_), weight_);              \
        __asm__("vrsqrt Q, %1x, %2x" : "=h"(q_) : "j"(scale_), "j"(sum_));  \
        saved_[0] = sum_;                                                   \
        __asm__("qmfc2.ni %0, %1" : "=r"(bits_) : "j"(sum_));               \
        if (bits_) {                                                        \
            __asm__("vwaitq" : : "h"(q_));                                  \
            __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(copy_));        \
        } else {                                                            \
            __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(v_));       \
        }                                                                   \
    }

/*
 * vu0_resize_late(v, length): vu0_resize_at with the ones made only for the
 * sum and the length moved after it. In a loop GCC moves a constant out when
 * its life is long enough: vu0_resize_at and vu0_resize_copy make the ones
 * first, so they leave the loop into a spill slot, and vu0_resize_own_ones
 * uses the length at once, so that stays in the loop. The disc keeps the ones
 * inside (`vmaxw vf2; vmove vf6, vf2`, vf6 for the later sums) and the
 * length (1.75) in $f21 outside.
 *
 * US listings (each function name once): the ones copied to a second
 * register in front of a sum that overwrites the first: 176 sites in 161
 * functions. That counts the copy only, not this helper:
 * how many need it was not tested; one exact user so far.
 *
 * SN 2.95.3, func_L00_006B1190 (2136 bytes), tested 2026-12-24, only the
 * resize changed; length in bytes:
 *   this helper                       MATCH
 *   vu0_sum_lo_xyz for the sum        2152
 *   out = r for vu0_copy              2128
 *   the length moved first            2132
 *   vu0_resize_at, vu0_resize_copy    2152
 *   vu0_resize_own_ones               2160
 */
static __inline__ vu0_q vu0_resize_late(const vu0_q *v, f32 length) {
    vu0_q r, out, sum, scale;
    vu0_q saved[2];
    s32 bits, word, q;

    r = *v;
    out = vu0_copy(r);
    sum = vu0_sum_xyz(vu0_mul(out, out), vu0_ones());
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

/*
 * vu0_resize_at_acc2(v, length, acc): vu0_resize_at_acc whose sum names the
 * squares once per place in vadday (%1, %2y). The instructions are the same;
 * the squares count one reference more, so the register allocator serves them
 * before the length.
 *
 * SN 2.95.3, tested 2026-12-24, only this body changed:
 *   func_L01_0055CC10      this helper 0   vu0_resize_at_acc 12 words other
 *   func_L41_0041A048      this helper 21 words   vu0_resize_at_acc 0
 *   func_L01_00428C20, func_L01_004292E8, func_00452E98: 0 with both
 */
static __inline__ vu0_q vu0_resize_at_acc2(const vu0_q *v, f32 length, s32 *acc) {
    vu0_q weight = vu0_ones();
    vu0_q out, r, squares, sum, scale;
    vu0_q saved[2];
    s32 bits, q, word;

    r = *v;
    word = vu0_word(length);
    __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));
    out = r;
    squares = vu0_mul(out, out);
    __asm__("vadday.x ACC, %1, %2y" : "=l"(*acc) : "j"(squares), "j"(squares));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(squares), "l"(*acc));
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r) : "hi");
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

/* vu0_zero_q_apart(): vu0_zero_q() (`por rA, $0, $0`) with vu0_zero()'s second output. FAKEMATCH: no instruction names a.
 * combine puts an asm with one output into the move to the argument register, so the zero then sorts with the moves;
 * with a second output it stays where it is written, in front of all of them.
 * US: one site known, func_L01_00496CB0 (por t0 before lq a2; move a1, the call of func_L01_00598520).
 * SN 2.95.3, same C, only the zero changed: this 0; vu0_zero_q(), vu0_zero_r(), plain 0, a local, a one-member struct,
 * pcpyld_asm(0, 0), six inline wrappers, three prototypes: 12 bytes (3 rows in another order); __builtin_por: 4 bytes too long. */
static __inline__ vu0_q vu0_zero_q_apart(void) {
    vu0_q r;
    s32 a;
    __asm__("por %0, $0, $0" : "=r"(r), "=l"(a));
    return r;
}

/*
 * vu0_lit_x_once(value): vu0_lit_x that gcse leaves alone, so that loop.c moves the constant out of the loop.
 * FAKEMATCH: li.s does not touch HI. The clobber makes the asm a PARALLEL, which gcse does not take and loop.c does; an asm
 * with one output and no clobber goes to the top of the block in front of the loop.
 * SN 2.95.3, func_L01_003E7D58 (624 bytes): this macro 0; vu0_scalar 5 words; vu0_lit_x, vu0_const_x 16 bytes of frame more.
 */
#define vu0_lit_x_once(value)                                           \
    __extension__({                                                     \
        vu0_q x_;                                                       \
        __asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value)) : "hi");   \
        x_;                                                             \
    })

/*
 * vu0_float_lit(value): vu0_float_x for a constant written at the call,
 * `lui a; daddu b, a, $zero; qmtc2 b, vf`. vu0_float_x is an inline, so its
 * parameter puts the constant in a float variable, which goes to an FP register
 * (li.s, mfc1). As a macro the constant itself is the operand: the reload
 * builds it in a general register and two uses side by side share it.
 *
 * US and level listings (each function name once): a constant copied with
 * daddu for a qmtc2 stands at 2 sites, both in func_L01_00417070.
 *
 * SN 2.95.3, func_L01_00417070 (932 bytes), tested 2026-12-24, the same C
 * with only these two constants changed:
 *   this macro                        0
 *   vu0_const_x(0x447E0000)         928 bytes
 *   vu0_lit_x(1016.0f)              928 bytes
 *   vu0_scalar(0x447E0000)          928 bytes
 *   vu0_float_x(1016.0f)            936 bytes
 *   vu0_from_float(1016.0f)         940 bytes
 * func_L01_00417070.
 */
#define vu0_float_lit(value)                                      \
    __extension__({                                              \
        vu0_q x_;                                                \
        __asm__("move %0, %1" : "=r"(x_) : "r"((f32)(value)));    \
        x_;                                                      \
    })

/*
 * vu0_w_float_plain(w): vu0_w_float without its scratch output. SN 2.95.3, func_L01_0048B0C0 (1344 bytes, two uses beside
 * five of vu0_w_float), points of the listing: this helper 0, vu0_w_float 4, vu0_upper((u64)vu0_word(w) << 32) 16.
 */
static __inline__ vu0_q vu0_w_float_plain(f32 w) {
    u64 zw;

    __asm__("dsll32 %0, %1, 0" : "=r"(zw) : "r"(w));
    return vu0_upper(zw);
}

/*
 * vu0_below_z(a, b): whether a's z is below b's: vsubz.z into $vf0, five vnop and the flag register $vi17 in one asm, as
 * vu0_moved. The only vsubz.z into $vf0 of the image. func_L01_0056E4B0.
 */
static __inline__ s32 vu0_below_z(vu0_q a, vu0_q b) {
    s32 flags;

    __asm__("vsubz.z $vf0, %1, %2z\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2.ni %0, $vi17"
            : "=r"(flags) : "j"(a), "j"(b));
    return flags & 0xF0;
}

/*
 * vu0_sqrt_again(sum, saved): vu0_sqrt on lines of its own, for the second of two arms that both end with a root: cross-jumping
 * merges two asm statements of one line, and the disc keeps both `vaddq.x`. func_L01_005D4E18 (220 bytes).
 */
static __inline__ vu0_q vu0_sqrt_again(vu0_q sum, vu0_q *saved) {
    vu0_q root;
    s32 q;

    saved[0] = sum;
    __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum));
    __asm__("vwaitq" : : "h"(q));
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "h"(q));
    saved[1] = root;
    return root;
}

/*
 * vu0_const_word(word): a whole word constant by one li of the source.
 * SN 2.95.3 splits a plain constant (lui; ori) before its first scheduler, and
 * the two halves then pair with other instructions. Where lui and ori stand
 * as one instruction in the schedule, the source had an asm.
 *
 * SN 2.95.3, func_L07_003CA740 (1864 bytes), tested 2026-12-24, eight stores
 * of 0xFF030303 with only the constant changed; cc1 text score, 27 = exact
 * (address wording only):
 *   this macro                                   27
 *   0xFF030303 as u32, s32, u64, s64, vu0_q      93
 *   built from four bytes by shifts              93
 *   vu0_const_x(word)                            92
 * func_L07_003CA740.
 */
#define vu0_const_word(word)                         \
    __extension__({                              \
        u32 w_;                                  \
        __asm__("li %0, %1" : "=r"(w_) : "i"(word)); \
        w_;                                      \
    })

/* vu0_store_quad(out, v): stores a vector through a general register (qmfc2, then sq): the disc has this pair on stores through a pointer where a plain
 * assignment gives sqc2. 41 sites in 40 functions; exact in func_00477E10. One operand each way, no clobber. Tested with
 * SN v1.36 only. */
static __inline__ void vu0_store_quad(vu0_q *out, vu0_q v) {
    __asm__("sq %1, %0" : "=m"(*out) : "r"(v));
}

/*
 * vu0_cross_to(out, a, b): vu0_cross_xyz made in out itself, a macro: through a value of its own cse puts a later copy of out
 * in front of the cross. vu0_square_self(v): v's lanes squared in v itself. vu0_sum4_own(v, acc): vu0_sum4_acc with ones of its
 * own that become the sum. SN 2.95.3, func_0043E500 (1032 bytes), only the one step changed: vu0_cross_xyz or vu0_cross_acc 4 bytes
 * short; vu0_square, vu0_mul 4 to 8 bytes short; vu0_sum4_acc 54 and 82 bytes differ.
 */
#define vu0_cross_to(out, a, b)                                                                 \
    {                                                                                           \
        vu0_q a_ = (a);                                                                         \
        s32 acc_;                                                                               \
        out = b;                                                                                \
        __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc_) : "j"(a_), "j"(b));                      \
        __asm__("vopmsub.xyz %0, %1, %2" : "+j"(out) : "j"(b), "j"(a_), "l"(acc_));             \
    }

#define vu0_square_self(v) __asm__("vmul.xyzw %0, %0, %0" : "+j"(v))

#define vu0_sum4_own(v, acc)                                                                    \
    __extension__({                                                                             \
        vu0_q sum_, v_ = (v);                                                                   \
        __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(sum_));                                     \
        __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_));                                 \
        __asm__("vmaddaz.x ACC, %1, %2z" : "+l"(acc) : "j"(sum_), "j"(v_));                     \
        __asm__("vmaddw.x %0, %0, %1w" : "+j"(sum_) : "j"(v_), "l"(acc));                       \
        sum_;                                                                                   \
    })

/*
 * vu0_lane_w_fp(v): vu0_lane_w with the operand "mr" for "m*r": the float then prefers an FP register (`lwc1 f0; .. mfc1 t5, f0`),
 * where "m*r" gives a general one with the mfc1 straight behind the lwc1. The operand is always the vector's memory, as in
 * vu0_lane_w. Tested 2026-12-24 in func_00446E90 (near miss): 86 points for 268.
 */
static __inline__ f32 vu0_lane_w_fp(vu0_q v) {
    f32 r;
    vu0_q a, b;

    __asm__("lwc1 %0, 12+%3" : "=f"(r), "=r"(a), "=r"(b) : "mr"(v));
    return r;
}

/*
 * vu0_load_x_spilled(f): the x lane from a float variable that reload left on the stack: `lw v0, K(sp); qmtc2 v0, vf`.
 * FAKEMATCH: "mr" lets the float be a register, and the text would not assemble then; it is how reload may give the variable a slot of
 * its own late. With "m" (vu0_load_x) the slot comes too early, with "r" or "m*r" the float takes a saved register.
 * SN 2.95.3, func_L01_004F4CB0 (1596 bytes), points of the listing: this 0, vu0_load_x 108, "m*r" 220.
 */
static __inline__ vu0_q vu0_load_x_spilled(f32 value) {
    vu0_q x;

    __asm__("lw %0, %1" : "=r"(x) : "mr"(value));
    return x;
}

/*
 * vu0_turn_dead(v, m): a turn whose result nobody reads: vmulax, vmadday and vmaddaz are on the disc, no vmaddw and no store.
 * FAKEMATCH: no instruction writes out_. A macro, because an inline's static word would go into every file that has the header. An output in memory is what keeps the last step without making it a barrier: the next
 * call's arguments stand in front of it, so the original was no volatile asm. func_L01_00517990 (1336 bytes).
 */
#define vu0_turn_dead(v, m)                                                                                 \
    {                                                                                                       \
        s32 acc_;                                                                                           \
        static s32 out_;                                                                                    \
        vu0_q v_ = (v);                                                                                     \
        const vu0_q *m_ = (m);                                                                              \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc_) : "j"(m_[0]), "j"(v_));                             \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc_) : "0"(acc_), "j"(m_[1]), "j"(v_));                 \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=m"(out_) : "l"(acc_), "j"(m_[2]), "j"(v_));                 \
    }

/*
 * vu0_unpack_bytes(out, packed), vu0_unpack_shorts(out, packed): four unsigned bytes, or four signed 16-bit numbers, as four floats,
 * through $vf15: one asm each. They are the whole of func_004538A0 and func_004538E0.
 */
static __inline__ void vu0_unpack_bytes(vu0_q *out, u32 packed) {
    __asm__("pextlb %0, $0, %0\n\tpextlh %0, $0, %0\n\tqmtc2.ni %0, $vf15\n\tvitof0.xyzw $vf15, $vf15\n\tsqc2 $vf15, %1"
            : "=r"(packed), "=m"(*out) : "0"(packed) : "vf15");
}

static __inline__ void vu0_unpack_shorts(vu0_q *out, vu0_q packed) {
    __asm__("pextlh %0, %0, $0\n\tpsraw %0, %0, 16\n\tqmtc2.ni %0, $vf15\n\tvitof0.xyzw $vf15, $vf15\n\tsqc2 $vf15, %1"
            : "=r"(packed), "=m"(*out) : "0"(packed) : "vf15");
}

/*
 * vu0_quat_blend(r, a, b, t): r is the quaternion a blended to b by t along the shorter way, made one long. One hand-written block with
 * registers of its own ($8, $9, $vf15 ..) and a nop in the slot of its branch. It is the whole of func_004FE228.
 */
static __inline__ vu0_q vu0_quat_blend(vu0_q a, vu0_q b, f32 t) {
    vu0_q r;

    __asm__ __volatile__(
        ".set noreorder\n"
        "mfc1 $8, %3\n"
        "qmtc2.ni $8, $vf23\n"
        "qmtc2.ni %1, $vf15\n"
        "qmtc2.ni %2, $vf16\n"
        "vsubx.w $vf23, $vf0, $vf23x\n"
        "vaddw.xyz $vf27, $vf0, $vf0w\n"
        "vmulw.xyzw $vf15, $vf15, $vf23w\n"
        "vmulx.xyzw $vf16, $vf16, $vf23x\n"
        "vadd.xyzw $vf24, $vf15, $vf16\n"
        "vmul.xyzw $vf26, $vf15, $vf16\n"
        "vmul.xyzw $vf25, $vf24, $vf24\n"
        "vaddax.y ACC, $vf26, $vf26x\n"
        "vmaddaz.y ACC, $vf27, $vf26z\n"
        "vmaddw.y $vf26, $vf27, $vf26w\n"
        "vadday.x ACC, $vf25, $vf25y\n"
        "vmaddaz.x ACC, $vf27, $vf25z\n"
        "vmaddw.x $vf25, $vf27, $vf25w\n"
        "qmfc2.ni $9, $vf26\n"
        "bgez $9, .Lnear\n"
        "nop\n"
        "vsub.xyzw $vf24, $vf15, $vf16\n"
        "vmul.xyzw $vf25, $vf24, $vf24\n"
        "vadday.x ACC, $vf25, $vf25y\n"
        "vmaddaz.x ACC, $vf27, $vf25z\n"
        "vmaddw.x $vf25, $vf27, $vf25w\n"
        "nop\n"
        ".Lnear:\n"
        "vrsqrt Q, $vf0w, $vf25x\n"
        "vwaitq\n"
        "vmulq.xyzw $vf15, $vf24, Q\n"
        "qmfc2.ni %0, $vf15\n"
        ".set reorder\n"
        : "=r"(r) : "r"(a), "r"(b), "f"(t)
        : "$8", "$9", "vf15", "vf16", "vf23", "vf24", "vf25", "vf26", "vf27");
    return r;
}

/*
 * vu0_quat_rows_held(rows, q, acc): vu0_quat_rows with the rows as variables in vf27, vf28 and vf29, where the VU0
 * program at 0xD28 leaves them, and stored by plain C. acc is the caller's variable for ACC, which the program writes: a
 * later sum on the same variable (vu0_sum_acc, vu0_turn4_row) stays behind the call.
 *
 * US listings: a sqc2 of vf27, vf28 or vf29 in a branch slot in 8 functions; GCC puts no asm there, so the store is the
 * compiler's own.
 *
 * SN 2.95.3, func_L00_005B8420 (4768 bytes, three calls), tested 2026-12-24, the same C with only this call changed;
 * points of the text score, 0 = exact:
 *   this helper                0
 *   vu0_quat_rows_apart       36
 *   vu0_quat_rows             54
 */
#define vu0_quat_rows_held(rows, q, acc)                                       \
    {                                                                          \
        register vu0_q x_ __asm__("vf27"); /* FAKEMATCH: register pin: the program's fixed result register */ \
        register vu0_q y_ __asm__("vf28"); /* FAKEMATCH: register pin: the same */ \
        register vu0_q z_ __asm__("vf29"); /* FAKEMATCH: register pin: the same */ \
        s32 in_;                                                               \
        __asm__("vmove.xyzw $vf15, %1" : "=h"(in_) : "j"(q) : "vf15");         \
        __asm__("vcallms 0xD28\n\tvnop"                                        \
                : "=l"(acc), "=j"(x_), "=j"(y_), "=j"(z_) : "h"(in_));         \
        (rows)[0] = x_;                                                        \
        (rows)[1] = y_;                                                        \
        (rows)[2] = z_;                                                        \
    }

/*
 * vu0_normalize_sum_in(unit, saved, sum): vu0_normalize_sum with the caller's two slots.
 * func_L00_005B8420 (seven sites): this helper 0 points, vu0_normalize_sum 1387 (the frame grows).
 */
static __inline__ void vu0_normalize_sum_in(vu0_q *unit, vu0_q *saved, vu0_q sum) {
    s32 bits, q;

    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        vu0_q r;

        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
        *unit = r;
    } else {
        vu0_q zero;

        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        *unit = saved[1] = zero;
    }
}

/*
 * vu0_resize_test(length, sum, state): the middle of a resize that is written out in the function: the word of the length,
 * vrsqrt with the squared length sum, and the word of sum, which is 0 for a zero vector. All of it on one source line with
 * the test, since ps2eeas puts a nop behind an instruction where a source line ends:
 *     if (vu0_resize_test(length, sum, q)) vu0_resize_product(out, r, q) else out = vu0_clear_xyz(v);
 * vu0_resize_product(out, r, state): vwaitq; out = r * Q. state is read and written by vmulq, r stays a register of its own.
 * SN 2.95.3, func_L01_00483578 (1300 bytes, four resizes with the ones and the sum first): these two 0; vu0_times_q or
 * vu0_wait_times_q behind the test, vu0_resize_in, _into, _open_in, _copy_in, _copy_apart_in: size.
 */
#define vu0_resize_test(length, sum, state)                                                                           \
    __extension__({                                                                                                   \
        vu0_q scale_;                                                                                                 \
        s32 word_;                                                                                                    \
        __asm__("mfc1 %0, %1" : "=r"(word_) : "f"(length));                                                           \
        __asm__("qmtc2 %1, %0" : "=j"(scale_) : "r"(word_));                                                          \
        __asm__("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(scale_), "j"(sum));                                          \
        vu0_low_word(sum);                                                                                            \
    })
#define vu0_resize_product(out, r, state)                                                                             \
    {                                                                                                                 \
        __asm__("vwaitq" : : );                                                                                       \
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(state) : "0"(r), "h"(state));                                 \
    }

/*
 * vu0_normalize_slot(unit): vu0_normalize with ACC in the slot saved[1] (vu0_sum_slot_xyz), the twin of vu0_resize_at_slot. vadday
 * is then a store for the scheduler: it stays behind a store through a pointer in front of it.
 * SN 2.95.3, func_L01_0052C5F0 (1368 bytes), tested 2026-12-24, points of the text: this helper 0; vu0_normalize about 77 (vadday and
 * vmaddz of the second normalize in front of the vu0_spin_back before it); vu0_normalize_sum_in with the same sum 141.
 */
static __inline__ void vu0_normalize_slot(vu0_q *unit) {
    vu0_q saved[2], sum;
    s32 bits, q;

    sum = vu0_sum_slot_xyz(vu0_mul(*unit, *unit), vu0_ones(), &saved[1]);
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        vu0_q r;

        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
        *unit = r;
    } else {
        vu0_q zero;

        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        *unit = saved[1] = zero;
    }
}

/*
 * vu0_spin_back_acc(v, q, acc): vu0_spin_back with the caller's variable for ACC, a macro as vu0_spin_acc is.
 * vu0_resize_begin_acc(v, length, acc): vu0_resize_at of the vector at v with the same variable, by value.
 * SN 2.95.3, func_0043BB50 (3136 bytes, four turns and their resizes on one acc), tested 2026-12-24: these two 0; with vu0_spin_back GCC
 * stops ("asm needs too many reloads"); with vu0_resize_acc 4 bytes more; with vu0_resize_at_acc or _acc2 "impossible register
 * constraint".
 */
#define vu0_spin_back_acc(v, q, acc)                                                \
    __extension__({                                                                 \
        vu0_q v_ = (v), q_ = (q), t_;                                               \
        __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(q_), "j"(v_));          \
        __asm__("vmsubaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(v_), "j"(q_));         \
        __asm__("vopmsub.xyz %0, %2, %3" : "=j"(t_), "+l"(acc) : "j"(v_), "j"(q_)); \
        __asm__("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q_), "j"(t_));          \
        __asm__("vmaddaw.xyz ACC, %1, $vf0w" : "+l"(acc) : "j"(v_));                \
        __asm__("vopmsub.xyz %0, %1, %2" : "+j"(v_) : "j"(t_), "j"(q_), "l"(acc));  \
        v_;                                                                         \
    })

#define vu0_resize_begin_acc(v, length, acc)                                                                        \
    __extension__({                                                                                                 \
        vu0_q out__, r__, sum__, weight__, saved__[2];                                                              \
        s32 bits__, state__;                                                                                        \
        weight__ = vu0_ones();                                                                                      \
        vu0_resize_begin(v, length, vu0_sum_acc(vu0_mul(out__, out__), weight__, acc), r__, out__, sum__, state__); \
        saved__[0] = sum__;                                                                                         \
        __asm__("qmfc2.ni %0, %1" : "=r"(bits__) : "j"(sum__));                                                     \
        if (bits__) {                                                                                               \
            __asm__("vwaitq" : : "h"(state__));                                                                     \
            __asm__("vmulq.xyz %0, %0, Q" : "=j"(out__), "=h"(state__) : "0"(r__));                                 \
        } else {                                                                                                    \
            __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out__));                                                       \
        }                                                                                                           \
        out__;                                                                                                      \
    })

/*
 * vu0_word_x(word), vu0_rsqrt_by(length, sum, state): two steps of a resize that is written out in the function, one step a line, for a
 * resize with the caller's ACC whose vrsqrt stands on a line of its own (ps2eeas then puts its nops in front of it):
 *     word = vu0_word(length); sum = vu0_sum_acc(vu0_mul(v, v), ones, acc); scale = vu0_word_x(word); r = v;
 *     vu0_rsqrt_by(scale, sum, state); saved[0] = sum; nonzero = vu0_low_word(sum);
 *     if (nonzero) { vu0_resize_product(out, r, state); } else { out = vu0_clear_xyz(v); }
 * SN 2.95.3, func_L01_004A5E38 (1376 bytes), tested 2026-12-24: these steps 0; vu0_resize_acc (the same on one line) 8 bytes short; the
 * steps in an inline, with acc its own, by value or by address, 56 bytes and more too long.
 */
static __inline__ vu0_q vu0_word_x(s32 word) {
    vu0_q v;

    __asm__("qmtc2 %1, %0" : "=j"(v) : "r"(word));
    return v;
}

#define vu0_rsqrt_by(length, sum, state) __asm__("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(length), "j"(sum))

/*
 * vu0_sqrt_onto(out, sum, saved): vu0_sqrt_ones whose root is made in out, a
 * variable of the caller, with the caller's two slots. For places where the
 * disc uses the root's register again for the next vector: `sqc2 vf1,16(sp)`
 * in front of `lqc2 vf1,(point)`. With one variable for the root and the
 * vector the load waits for the store; with the root in a variable of its own
 * the first scheduling pass puts the load in front of it. An inline cannot do
 * it, because cse copies its result away.
 * SN 2.95.3, tested 2026-12-24, func_L01_004B8388 (2124 bytes) and
 * func_L01_00488010 (2100 bytes): this macro 0, vu0_sqrt_ones 6 words,
 * 14 other forms 6 words and more.
 */
#define vu0_sqrt_onto(out, sum, saved)                                         \
    {                                                                          \
        vu0_q sum__ = (sum);                                                   \
        s32 q__;                                                               \
        (saved)[0] = sum__; __asm__("vsqrt Q, %1x" : "=h"(q__) : "j"(sum__));  \
        __asm__("vwaitq" : : "h"(q__));                                        \
        out = vu0_ones();                                                      \
        __asm__("vaddq.x %0, $vf0, Q" : "+j"(out) : "h"(q__));                 \
        (saved)[1] = out;                                                      \
    }

/*
 * vu0_spin_on_acc(v, q, acc): vu0_spin_acc whose first vopmula also reads acc
 * ("+l": it writes only x, y and z of ACC, the w lane is kept). For a turn that
 * stands right behind a cross product with the same acc.
 *
 * With "=l" the variable dies in the vopmsub that ends the cross product, and
 * GCC's first scheduling pass prefers, of two instructions of equal priority,
 * the one that ends a register's life: it puts that vopmsub in front of the
 * `vmulx.xyzw` that scales the quaternion. The disc has the vmulx first.
 *
 * SN 2.95.3, tested 2026-12-24, the same C with only the first of three turns
 * behind two vu0_cross_acc changed; differing words:
 *                         this helper   vu0_spin_acc
 *   func_L01_0050FD20          0             2
 *   func_L01_00444CC8          0             2
 *   func_L01_0050CE48          0             2
 *   func_L01_004F8D60          0             2
 * All turns of func_L01_0050FD20 with this helper: 0, but other stack slots.
 */
#define vu0_spin_on_acc(v, q, acc)                                          \
    __extension__({                                                         \
        vu0_q v_ = (v), q_ = (q), t_;                                       \
        __asm__("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q_), "j"(v_));  \
        __asm__("vmaddaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(v_), "j"(q_)); \
        __asm__("vopmsub.xyz %0, %1, %2" : "=j"(t_) : "j"(v_), "j"(q_), "l"(acc));\
        __asm__("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q_), "j"(t_));  \
        __asm__("vmaddaw.xyz ACC, %1, $vf0w" : "+l"(acc) : "j"(v_));        \
        __asm__("vopmsub.xyz %0, %1, %2" : "+j"(v_) : "j"(t_), "j"(q_), "l"(acc));\
        v_;                                                                 \
    })

/*
 * vu0_turn_to(v, offset): v turned so that the lane at a byte offset comes first (`nop; nop; nop; mtsab offset, 0; qfsrv r, v, v`): a lane that is
 * picked by a number in a register. VU0's macro instructions name their lanes, so nothing else in vu0.h can do it, and GCC has no pattern for
 * qfsrv (__builtin_qfsrv is a call). Then: vec_x(r) for a float, vu0_store_x / vu0_store_here for a word in memory, vu0_first_lane(r) for vu0_w_float.
 *
 * US listings with this shape (each function name once): func_00476C80 (3), func_00495840 (7), func_00495B90 (7), func_004DDFE8 (1), func_004FDD10 (3),
 * func_L00_00672068 (31), func_L15_004DFE90 (1), func_L15_004EA440 (3), func_L15_004EA508 (2), func_L15_004EAE48.
 *
 * SN 2.95.3, func_L15_004EA440 (200 bytes), the same C with only the way from the quadword to the float changed:
 *   vu0_first_lane (move)              0
 *   (s32) or (u32) of the quadword     size (+24)
 *   (u64) of the quadword              43 bytes (por for daddu, registers)
 *   union, scalar member or array      size (+12 to +24) or 118 bytes (over the stack)
 *   *(s32 *)&saved                     118 bytes (lw from the stack)
 * func_004FDD10 (264 bytes): vu0_store_x 0; a C store of vu0_first_lane size (+16).
 * func_004FDD10, func_L15_004EA440.
 */
static __inline__ vu0_q vu0_turn_to(vu0_q v, s32 offset) {
    vu0_q r;

    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2, 0\n\tqfsrv %0, %1, %1" : "=r"(r) : "r"(v), "r"(offset));
    return r;
}

/* vu0_first_lane(v): the x lane as a float in a general register (`daddu`), the way vec_w_r ends. For vu0_w_float, where vec_x would go through the FPU. */
static __inline__ f32 vu0_first_lane(vu0_q v) {
    f32 r;

    __asm__("move %0, %1" : "=r"(r) : "r"(v));
    return r;
}

/*
 * vu0_lane_by(v, lane): one lane of a vector, picked by its number, as a float: vu0_turn_to, the turned quadword stored to a slot of its own (every
 * site has that sq), then `mtc1`. The scratch a stands for a register that the read keeps busy (as in vec_y and vec_z): no instruction names it.
 * FAKEMATCH: the disc schedules as if a general register were written between the qfsrv and the next call. Cause, from the sched2 dump of
 * func_L15_004EA508: the lq of the vector and the li of the offset have equal priority, and rank_for_schedule takes the one with more dependents.
 * The li's $v1 is written again only behind both calls, so it has 4 dependents against 3 and goes first; on the disc the lq does.
 *
 * SN 2.95.3, the same C with only this read changed, differing words:
 *                              func_00476C80   func_L15_004EA508   func_L15_004DFE90
 *   this helper                      0                 0                   0
 *   vec_x (no scratch)              21                 2                   0
 *   the scratch on the qfsrv asm     -                 6                   0
 * About 160 earlier forms of func_00476C80 (o108, o124) had 15 words or more.
 */
static __inline__ f32 vu0_lane_by(vu0_q v, s32 lane) {
    vu0_q saved[1];
    f32 r;
    s32 a;

    v = vu0_turn_to(v, lane * 4);
    saved[0] = v;
    __asm__("mtc1 %2, %0" : "=f"(r), "=r"(a) : "r"(v));
    return r;
}

/*
 * vu0_clear_here(): vu0_clear as a macro. The instruction is the same; what differs is its place. GCSE numbers the values it shares by the hash of
 * their expression modulo its table size, the hash of an asm is template + FILE + LINE, and the spill slots follow that order. An inline of this
 * header is always vu0.h and its own line; a macro takes the file and line of its use, as an operator written out in the original source did.
 *
 * Dumps (.gcse, hash % table size; the disc's slots in ascending order). func_L01_00466350, 173 entries: &m[2] 2, &vars->end 60, vu0_ones 119,
 * &path[1] 127, clear, &vars->start 169. vu0_clear always has 3535, which is 75 there, and with 3535 no table size from 91 to 331 gives the
 * disc's order; the macro lies between 128 and 168 for 41 lines in a row. func_L01_00502FD8: the same, no size from 251 to 701.
 * Only where a dump says so: everywhere else vu0_clear().
 * func_L01_00466350, func_L01_00502FD8.
 */
#define vu0_clear_here()                                      \
    __extension__({                                          \
        vu0_q none_;                                         \
        __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(none_));   \
        none_;                                               \
    })

/*
 * vec_x_here(v): vec_x as a macro, for one lane that the disc reads again at each use (two `mtc1` of the same register). GCC takes two asms for the
 * same value when template, operands, file and LINE agree: an inline of this header has one line, so the second read is dropped; a macro has the
 * line of its use. SN 2.95.3, func_00495840 (844 bytes), the lane compared with two limits on two lines: this macro 0, vec_x 8 bytes short.
 * func_00495840.
 */
#define vec_x_here(v)                                 \
    __extension__({                                   \
        f32 f_;                                       \
        __asm__("mtc1 %1, %0" : "=f"(f_) : "r"(v));   \
        f_;                                           \
    })

/*
 * vu0_resize_line(v, length): vu0_resize_copy with a "hi" clobber at vmulq (Q is gone, as in vu0_resize_at_slot), the sum in saved[1]
 * and the whole body on ONE source line: ps2eeas then puts one nop in front of vrsqrt instead of two, as on the disc.
 * SN 2.95.3, func_005274A0 (18004 bytes), 52B00C to 52B064, only this resize changed:
 *   this helper                                    0
 *   the same, one step a line                size (+4, the second nop)
 *   vu0_resize_copy                          size (+12)
 *   vu0_resize_at, _at_slot, _own            size (+4), sum at 0x40(sp) for 0x50
 */
static __inline__ vu0_q vu0_resize_line(vu0_q v, f32 length) {
    vu0_q out, sum, weight = vu0_ones(); vu0_q saved[2]; s32 bits, state; vu0_resize_start(v, length, weight, out, sum, state); saved[1] = sum; __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum)); if (bits) { __asm__("vwaitq" : : "h"(state)); __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(v) : "hi"); } else { __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out)); } return out;
}

/*
 * vu0_times_q_last(v, state): vu0_times_q for the last use of Q. The "hi" clobber at vmulq says that Q is gone, as in
 * vu0_resize_at_slot, vu0_resize_at_acc and vu0_resize_at_acc2; a second output "=h"(state) (vu0_resize_product) says the same, but
 * counts the vector twice, and it is then served before the next turned vector in the register allocator.
 * SN 2.95.3, func_L15_004DD658 (2140 bytes, six resizes), only this step changed, bytes that differ:
 *   this helper                        0
 *   vu0_resize_product               176
 *   vu0_times_q, vu0_wait_times_q   size (8 bytes short)
 *   vwaitq without state            size (48 bytes short)
 */
static __inline__ vu0_q vu0_times_q_last(vu0_q v, s32 state) {
    vu0_q r;

    __asm__("vwaitq" : : "h"(state));
    __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v) : "hi");
    return r;
}

/*
 * vu0_store_x_star(dst, v): vu0_store_x (`sw` of the x lane) for a vector that stays in a VF register. "*" hides the letter when GCC picks
 * the register class of v: with "r" the root of a length moves to a general register (`qmfc2 v0; sq v0,0x10(sp)`), with "*r" it stays where
 * the VU0 steps left it, reload makes the qmfc2 for the sw, and the root itself is stored by sqc2, as on the disc. The same idea as "m*r" in
 * vu0_lane_x, _y and _z. Take vu0_store_x first.
 * SN 2.95.3, func_005274A0 (18004 bytes), the two places (5276DC, 52AA20), root from vu0_sqrt, differing lines at 52A970..52AAC0:
 *   "*r" (this helper)                0
 *   "r" (vu0_store_x)                22
 *   "r*j"                            22
 *   qmfc2 and sw in one asm, "j"      4
 * func_005274A0.
 */
static __inline__ void vu0_store_x_star(f32 *dst, vu0_q v) {
    vu0_q a;
    __asm__("sw %2, %0" : "=m"(*dst), "=r"(a) : "*r"(v));
}

/*
 * vec_x_once(v): vec_x, made again at each call.
 * FAKEMATCH: mtc1 does not touch HI. The clobber makes the asm a PARALLEL, which gcse.c leaves alone (as in vu0_lit_x_once); gcse joins the
 * reads of vec_x and of vec_x_here in front of several loops into one, and the disc has a mtc1 of the same register in front of each loop.
 * SN 2.95.3, func_L01_004BE618 (7912 bytes), only this read changed: this helper 0, vec_x size 7924, vec_x_here size 7928.
 * func_L01_004BE618.
 */
static __inline__ f32 vec_x_once(vu0_q v) {
    f32 x;

    __asm__("mtc1 %1, %0" : "=f"(x) : "r"(v) : "hi");
    return x;
}

/*
 * vu0_turn4_hi(v, m): vu0_turn4 with the variable that stands for ACC in HI, not in LO. For a turn behind calls of 0xC60 that share one
 * vf15 variable: a call then has one dependent more in the second scheduling pass and goes in front of a mtc1 of the same priority.
 * SN 2.95.3, tested 2026-12-24, func_L01_0047FC20 (6288 bytes): this helper 0; vu0_turn4 12 bytes (mtc1 $v1, $f6 in front of
 * `vcallms 0xC60; qmfc2.i`, on the disc behind them); this helper with a vf15 variable for each call 12 bytes.
 * func_L01_0047FC20.
 */
static __inline__ vu0_q vu0_turn4_hi(vu0_q v, const vu0_q *m) {
    vu0_q r;
    s32 acc;
    __asm__("vmulax.xyzw ACC, %1, %2x" : "=h"(acc) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=h"(acc) : "0"(acc), "j"(m[1]), "j"(v));
    __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=h"(acc) : "0"(acc), "j"(m[2]), "j"(v));
    __asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r) : "h"(acc), "j"(m[3]), "j"(v));
    return r;
}

/*
 * vu0_scale_root2_apart(quat): vu0_scale_root2 whose product is a vector of its own (`vmulx.xyzw vfB, vfA, vfBx`: GCC puts it into the
 * register of the root), for a loop that scales one quaternion several times. One body, so the qmtc2 lives for one insn and stays in the loop.
 * SN 2.95.3, func_L01_0042B930 (2196 bytes), only this step changed:
 *   this helper                         0
 *   vu0_scale_root2, vu0_scale_by_word  a vmove in front of the first two products (+8)
 *   vu0_scale(quat, vu0_root2_x())      the three qmtc2 are hoisted and spilled (+24)
 */
static __inline__ vu0_q vu0_scale_root2_apart(vu0_q quat) {
    vu0_q root, r;
    s32 word;

    __asm__("lui %0, 0x3FB5" : "=r"(word));
    __asm__("ori %0, %0, 0x4F3" : "+r"(word));
    __asm__("qmtc2 %1, %0" : "=j"(root) : "r"(word));
    __asm__("vmulx.xyzw %0, %1, %2x" : "=j"(r) : "j"(quat), "j"(root));
    return r;
}

/*
 * vu0_resize_after_in(v, length, saved, acc): vu0_resize_in behind a step that wrote ACC (vu0_cross_acc with the same acc), as
 * vu0_sum_after is for a bare sum. vadday.x writes only the x lane of ACC, so acc is read as well as written. The vopmsub in front is then
 * not the last reader of acc: in the first scheduling pass (INSN_REG_WEIGHT) it no longer goes before an insn of the same priority.
 * SN 2.95.3, func_L01_0042B930 (2196 bytes), the first resize of a strip, a cross product in front of it:
 *   vu0_cross_acc and this helper        0
 *   vu0_cross_xyz or _acc, vu0_resize_in 8 bytes (the product and the constant of the length exchange f0 and f1)
 *   "+l" in vu0_resize_open_in           size (+8)
 *   "+l" in vu0_resize_copy_apart_in     size (+8)
 * func_L01_0042B930.
 */
static __inline__ vu0_q vu0_resize_after_in(vu0_q v, f32 length, vu0_q *saved, s32 acc) {
    vu0_q out, r, product, weight, sum, scale;
    s32 bits, word, q;

    weight = vu0_ones();
    product = vu0_mul(v, v);
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("vadday.x ACC, %1, %1y" : "+l"(acc) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); r = v; __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum)); saved[0] = sum; __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum)); if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r), "h"(q));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(v));
    }
    return out;
}

/*
 * vu0_normalize_over(unit): vu0_normalize whose sum of squares goes to a general register before it is stored, and whose
 * zero vector is made in the register of that sum (vu0_clear_xyz), so that gcse does not share it with another clear.
 *
 * SN 2.95.3, tested 2026-12-24, func_L01_003E2928 (748 bytes; func_L01_003E25D8 is its twin): this helper 0; vu0_normalize,
 * vu0_normalize_apart and vu0_normalize_slot 130 words; vu0_normalize_in 768 bytes; vu0_clear() instead of vu0_clear_xyz(sum) 127 words;
 * vu0_normalize_xyz, or vu0_low_word with vu0_start_unit and vu0_apply_unit_xyz, 740 bytes.
 * func_L01_003E2928, func_L01_003E25D8.
 */
static __inline__ void vu0_normalize_over(vu0_q *unit) {
    vu0_q saved[2], sum;
    s32 bits, acc, q;

    sum = vu0_sum_acc(vu0_mul(*unit, *unit), vu0_ones(), acc);
    bits = vu0_low_word(sum);
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
    if (bits) {
        vu0_q r;

        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
        *unit = r;
    } else {
        *unit = saved[1] = vu0_clear_xyz(sum);
    }
}

/*
 * vu0_resize_line_in(v, length, saved): vu0_resize_line whose sum goes to the caller's slot (saved = &saved[0] of a vu0_q saved[2]).
 * vu0_resize_line(v, length) is the same with &saved[1].
 * SN 2.95.3, func_L01_00460530 (7564 bytes), its two resizes at 461218 and 461DB8, only this step changed:
 *   this helper                               0
 *   vu0_resize_line                           2 words (the sum at 0x10(sp) for 0(sp), twice)
 *   vu0_resize_copy_in                        2526 bytes
 *   vu0_resize_apart, _copy_apart_in          size (+8, +4)
 *   vu0_resize_in, _own, _open_in, _after_in  size (+12 to +16)
 * func_L01_00460530.
 */
static __inline__ vu0_q vu0_resize_line_in(vu0_q v, f32 length, vu0_q *saved) {
    vu0_q out, sum, weight = vu0_ones(); s32 bits, state; vu0_resize_start(v, length, weight, out, sum, state); *saved = sum; __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum)); if (bits) { __asm__("vwaitq" : : "h"(state)); __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(v) : "hi"); } else { __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out)); } return out;
}

/*
 * vu0_set_w_one(v): v with w = 1, `vmove.w v, $vf0` with VF0 named in the asm. vu0_set_w(v, vu0_unit_r()) says the same with the
 * unit vector as an operand, which GCC may copy or keep. Take this one where the disc has only the vmove.w.
 * SN 2.95.3, func_L05_004A0BA0 (2272 bytes): this helper 0, vu0_set_w(v, vu0_unit_r()) 64 bytes longer.
 */
static __inline__ vu0_q vu0_set_w_one(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/*
 * vu0_turn_rows_acc(v, x, y, z, acc): vu0_turn_acc with the three rows by value. vu0_turn_acc reads them through a pointer, and
 * a local matrix then stays an address.
 * SN 2.95.3, func_L05_00466298 (2684 bytes): this helper 0, vu0_turn_acc 4 bytes short.
 */
#define vu0_turn_rows_acc(v, x, y, z, acc)                                            \
    __extension__({                                                                   \
        vu0_q r_, v_ = (v);                                                           \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v_));            \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v_)); \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v_)); \
        __asm__("vmaddw.xyzw %0, $vf0, %2w" : "=&j"(r_) : "l"(acc), "j"(v_));         \
        r_;                                                                           \
    })

/*
 * vu0_xy_const_q(x_word, y_word): vu0_xy_const with two 128-bit scratch registers. Where a scratch lives in a saved register, the disc saves
 * it with sq (func_L01_0048C618: $s0, $s1 and $s2, 48D248 to 48D274), and only a register set in a 128-bit mode is saved so.
 */
#define vu0_xy_const_q(x_word, y_word)                                    \
    __extension__({                                                       \
        vu0_q pair_, x_, y_;                                              \
        __asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %1, %0"             \
                : "=r"(x_), "=r"(y_), "=r"(pair_)                         \
                : "i"(x_word), "i"(y_word));                              \
        pair_;                                                            \
    })

/*
 * vu0_ones_here(): vu0_ones as a macro, the twin of vu0_clear_here: gcse hashes the asm with the C file's name and line, and the
 * spill slots follow the hash. Only where a dump says so (func_L01_0048C618).
 */
#define vu0_ones_here()                                      \
    __extension__({                                          \
        vu0_q ones_;                                         \
        __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(ones_)); \
        ones_;                                               \
    })

/*
 * vu0_normalize_by(unit, ones): vu0_normalize with the caller's vector of ones and ONE result variable for both arms. Set twice, the
 * zero is no loop invariant: loop.c hoists the vsub of vu0_normalize out of a loop, the disc has it in the loop.
 * SN 2.95.3, func_L01_0048C618 (6040 bytes, four loops), Mac score with the final path (6 = exact): this helper 6, vu0_normalize about 240
 * more (the zero hoisted and spilled in all four loops), vu0_normalize_slot worse still.
 * func_L01_0048C618.
 */
static __inline__ void vu0_normalize_by(vu0_q *unit, vu0_q ones) {
    vu0_q saved[2], sum, r;
    s32 bits, acc, q;

    sum = vu0_sum_acc(vu0_mul(*unit, *unit), ones, acc);
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
        *unit = r;
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r));
        *unit = saved[1] = r;
    }
}

/*
 * vu0_sum_late_ones(products): x + y + z of products in x of a vector of ones that is made between the two steps, so that the
 * ones live three insns only: loop.c then leaves the first ones of a loop where they are and hoists the copy of the others.
 * SN 2.95.3, func_L01_004C49D0 (4316 bytes), only this helper changed:
 *   this helper            0 bytes differ
 *   vu0_sum_own_ones       39
 *   vu0_sum_xy             48 bytes short
 * func_L01_004C49D0.
 */
static __inline__ vu0_q vu0_sum_late_ones(vu0_q products) {
    vu0_q sum;
    s32 acc;

    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(products));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(vu0_ones()), "j"(products), "l"(acc));
    return sum;
}

/*
 * vu0_resize_copy_xy_mul(v, length): vu0_resize_copy_xy whose squares are vu0_mul(r, r) instead of vu0_square(r): one mention more of
 * the copy, so it goes before the vector in global-alloc where the two tie. Worth a check where only these two registers are swapped.
 * SN 2.95.3, func_L01_004B04F8 (2684 bytes): this helper 0, vu0_resize_copy_xy 48 bytes more that differ. In vu0_resize_copy_xy itself the
 * same change breaks func_L01_004A9F50.
 */
static __inline__ vu0_q vu0_resize_copy_xy_mul(vu0_q v, f32 length) {
    vu0_q r, sum;
    vu0_q saved[2];
    s32 bits, q;

    vu0_resize_copy_begin(v, length, vu0_sum_xy(vu0_mul(r, r)), r, sum, q);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xy %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xy %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/*
 * vu0_c60_apart_acc(angle, vf15, acc): vu0_c60_acc with the angle's word in a variable of its own, as vu0_c60_apart has it. For a sine and
 * cosine in front of a vu0_cross_acc with the same acc: the disc has the first vopmula behind the call, and the lanes get a VF register.
 * acc must be a plain local (with its address taken GCC writes a copy, and the order is lost).
 * SN 2.95.3, func_L01_00408EC0 (2580 bytes), only this call changed:
 *   this helper           0
 *   vu0_c60_acc           size (8 bytes short)
 *   vu0_c60_apart         169 bytes differ
 */
#define vu0_c60_apart_acc(angle, vf15, acc)                                  \
    __extension__({                                                          \
        vu0_q word_, lanes_;                                                 \
        __asm__("mfc1 %0, %1" : "=r"(word_) : "f"(angle));                   \
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(word_) : "vf15");    \
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15"                         \
                : "=r"(lanes_), "=l"(acc) : "h"(vf15) : "vf15");             \
        lanes_;                                                              \
    })

/*
 * vu0_store_x_late(dst, v): the x lane of v to a float variable whose address is taken later, `qmfc2 r; sw r`. It is
 * vu0_store_x_star with the variable itself as the operand, and with "m*r" (as in vu0_lane_x): with "m" alone
 * purge_addressof has to give the variable its stack slot at this store; with "m*r" it stays a register until the call that
 * takes its address, so two such variables get their slots in the order of the calls.
 *
 * The store itself is one of the 72 sites of vu0_store_x (see there).
 * SN 2.95.3, tested 2026-12-24, func_L00_006CE4D8 (2308 bytes), only the store changed:
 *   this macro                                     0
 *   without the scratch output                     2 bytes
 *   "r" for "*r" (the vector)                     28 bytes
 *   "=m" for "=m*r"                              197 bytes (the two slots swapped, the address kept in $s0)
 *   *(s32 *)&length = vu0_low_word(v)            197 bytes
 *   vu0_store_here(length, v)                    204 bytes
 *   vu0_store_x / vu0_store_x_star(&length, v)    +4 bytes
 *   length = vu0_read_x(v)                        +4 bytes
 * func_L00_006CE4D8.
 */
#define vu0_store_x_late(dst, v)                                                        \
    __extension__({                                                                    \
        vu0_q a_;                                                                      \
        __asm__("sw %2, %0" : "=m*r"(dst), "=r"(a_) : "*r"(v));                        \
    })

/*
 * vu0_resize_self_acc(v, length, acc): vu0_resize_after_in in the parameter itself: v is copied in front of the vrsqrt, and vmulq and the
 * vsub of a zero vector write v again (vmove r, v .. vmove v, r; vmulq.xyz v). ACC is an s32 of the caller, by address.
 * SN 2.95.3, func_00433F30 (5060 bytes), only this call changed: this helper 0, vu0_resize_at_acc 40 bytes, vu0_resize_copy 24 bytes
 * longer. func_00433F30 (0x434588).
 */
static __inline__ vu0_q vu0_resize_self_acc(vu0_q v, f32 length, s32 *acc) {
    vu0_q r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits, word, q;

    word = *(s32 *)&length;
    weight = vu0_ones();
    product = vu0_mul(v, v);
    __asm__("vadday.x ACC, %1, %1y" : "=l"(*acc) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(*acc));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); r = v; __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(v), "=h"(q) : "0"(r), "h"(q));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(v) : "0"(v));
    }
    return v;
}

/*
 * vu0_sum_by(product, weight, acc): vu0_sum_acc as a function, so that its two steps have a source line of their own.
 * vu0_resize_at_line(v, length, acc): vu0_resize_at_acc as a macro on one source line behind that sum, with the compiler's own mfc1:
 * ps2eeas then puts one nop, not two, in front of the vrsqrt (a line label stands before the qmtc2).
 * SN 2.95.3, func_00433F30, only this call changed: this helper 0, vu0_resize_at_acc 8 bytes longer, vu0_resize_at 24 bytes longer.
 * func_00433F30 (0x4345E8).
 */
static __inline__ vu0_q vu0_sum_by(vu0_q product, vu0_q weight, s32 *acc) {
    vu0_q sum;

    __asm__("vadday.x ACC, %1, %1y" : "=l"(*acc) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(*acc));
    return sum;
}

#define vu0_resize_at_line(v, length, acc)                                                      \
    __extension__({                                                                             \
        vu0_q weight__ = vu0_ones(), out__, r__, sum__, scale__, saved__[2];                    \
        s32 bits__, state__, word__;                                                            \
        f32 length__ = (length);                                                                \
        r__ = *(v);                                                                             \
        word__ = *(s32 *)&length__;                                                             \
        __asm__("qmtc2.ni %1, %0" : "=j"(scale__) : "r"(word__));                               \
        out__ = r__;                                                                            \
        sum__ = vu0_sum_by(vu0_square(out__), weight__, acc);                                   \
        __asm__("vrsqrt Q, %1x, %2x" : "=h"(state__) : "j"(scale__), "j"(sum__));               \
        saved__[0] = sum__;                                                                     \
        __asm__("qmfc2.ni %0, %1" : "=r"(bits__) : "j"(sum__));                                 \
        if (bits__) {                                                                           \
            __asm__("vwaitq" : : "h"(state__));                                                 \
            __asm__("vmulq.xyz %0, %0, Q" : "=j"(out__) : "0"(r__) : "hi");                     \
        } else {                                                                                \
            __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out__));                                   \
        }                                                                                       \
        out__;                                                                                  \
    })

/*
 * vu0_cross_on_acc(old, a, b, acc): vu0_cross_acc whose vopmula also reads acc (it writes x, y and z of ACC, the w stays), for a cross
 * product behind another step of the same ACC. acc must have been set. A macro: GCC 2.9 cannot compile an inline that writes *acc.
 * SN 2.95.3, func_00433F30: this helper 0, vu0_cross_acc for the first of the two products 6 bytes. func_00433F30 (0x43458C).
 */
#define vu0_cross_on_acc(old, a, b, acc)                                                            \
    ({                                                                                              \
        vu0_q r__ = (old), a__ = (a), b__ = (b);                                                    \
        __asm__("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(a__), "j"(b__));                        \
        __asm__("vopmsub.xyz %0, %3, %2" : "+j"(r__) : "l"(acc), "j"(a__), "j"(b__));               \
        r__;                                                                                        \
    })

/*
 * vu0_z_const_low(z_word): vu0_z_const with the word as its first output and the pair as its second, the order that
 * vu0_xy_const has. The code is the same two lines; only the order in which local-alloc serves the two registers differs. The
 * pair (4 references in a loop, a life of 4 instructions) and the word (2, a life of 1) then have the same priority, and the
 * lower number, which is the first output, is served first.
 *
 * US listings (each function name once), a constant load and `pextlw rP, $zero, rW` right behind it: 238 sites in 133
 * functions, rP and rW always two registers.
 * SN 2.95.3, tested 2026-12-24, func_L01_00517EC8 (1428 bytes), only the zero pair of the last direction changed:
 *   this macro                                       0
 *   the word early-clobber as well                   0
 *   vu0_z_const                                     45 bytes (15 words)
 *   vu0_z_const, the word early-clobber             45 bytes
 *   one register for both                          249 bytes
 *   vu0_xy_const(0, 0)                              +4 bytes
 *   vu0_z_float_q(0.0f)                             -4 bytes (the zero is hoisted out of the loop)
 * func_L01_00517EC8.
 */
#define vu0_z_const_low(z_word)                                          \
    __extension__({                                                      \
        s32 z_;                                                          \
        vu0_q pair_;                                                     \
        __asm__("li %0, %2\n\tpextlw %1, $0, %0"                         \
                : "=r"(z_), "=r"(pair_) : "i"(z_word));                  \
        pair_;                                                           \
    })

/*
 * vu0_c60_out_acc(angle, vf15, acc): vu0_c60_acc whose call has vf15 as an output too, as vu0_call_c60 has it: the program leaves its
 * result in vf15 and the angle is gone. For calls behind a blend (vu0_lerp_acc) or a sum that shares acc. As an input only, vf15 dies in
 * the call, the first scheduler takes the call before the mfc1 of the next angle (same priority, smaller register weight), and the
 * angles' lives and $f registers change.
 * SN 2.95.3, tested 2026-12-24, func_0045A7F0 (6064 bytes, six calls behind a blend), only this helper changed:
 *   this helper                       0
 *   vu0_c60_acc                      19 bytes
 *   vu0_call_c60, vu0_c60_free_acc   size (6076; the blend goes behind the calls)
 * Not a new body for vu0_c60_acc: of its 7 matched users func_L00_006C59E0 then has 8 bytes wrong, the other 6 are exact.
 * func_0045A7F0.
 */
#define vu0_c60_out_acc(angle, vf15, acc)                                    \
    __extension__({                                                          \
        vu0_q lanes_;                                                        \
        __asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle));                  \
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15");   \
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15"                         \
                : "=r"(lanes_), "=h"(vf15), "=l"(acc) : "h"(vf15) : "vf15"); \
        lanes_;                                                              \
    })

/*
 * vu0_lerp_dead(a, t): a lerp whose result nobody reads: vaddax and vmsubax are on the disc, no vmaddx.
 * FAKEMATCH: no instruction writes out_. An output in memory is what keeps the last step, as in vu0_turn_dead: with ACC in LO
 * alone flow deletes both steps, and ACC as a register variable (vu0_acc.h) has no reload register in a function that divides.
 * func_L01_00559E08 (1860 bytes): this helper 0 bytes, ACC in vu0_acc does not compile (accum spilled for class HILO_REG).
 */
#define vu0_lerp_dead(a, t)                                                                             \
    {                                                                                                   \
        s32 acc_;                                                                                       \
        static s32 out_;                                                                                \
        vu0_q a_ = (a), t_ = (t);                                                                       \
        __asm__("vaddax.xyz ACC, %1, $vf0x" : "=l"(acc_) : "j"(a_));                                    \
        __asm__("vmsubax.xyz ACC, %2, %3x" : "=m"(out_) : "l"(acc_), "j"(a_), "j"(t_));                 \
    }

/*
 * vu0_lit_x_once_lo(value): vu0_lit_x_once behind a vu0_call_c60, whose vf15 lives in HI.
 * FAKEMATCH: li.s does not touch LO. The clobber makes the asm a PARALLEL, which gcse leaves in the loop; with "hi" the asm
 * depends on the call's vf15 and goes behind the reads of the call's result.
 * SN 2.95.3, func_0042F918 (876 bytes): this helper 0, vu0_lit_x_once 40 bytes, vu0_lit_x, vu0_const_x, vu0_float_x, vu0_float_lit and
 * vu0_move_x 4 to 24 bytes longer. func_0042F918.
 */
#define vu0_lit_x_once_lo(value)                                        \
    __extension__({                                                     \
        vu0_q x_;                                                       \
        __asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value)) : "lo");   \
        x_;                                                             \
    })

/*
 * vu0_cross_onto_slot(v, a): vu0_cross_onto with ACC in a slot of its own, saved[1], as vu0_sum_slot_xyz has it.
 * vu0_resize_slot(v, length): v scaled to a length, by value, a zero vector stays zero; ACC and then Q stand in the slot saved[1], and
 * the sum is stored before vrsqrt. For a cross and a resize in a loop beside an integer mult: with ACC in LO or Q in HI the mult has
 * to wait for them in the scheduler, on the disc it does not (`daddu a2, v0; mult a3, a0, a1` in front of vopmula).
 * SN 2.95.3, func_L41_00416798 (1692 bytes), points of the listing (6 = one instruction in another place):
 *   both                                            0
 *   vu0_cross_onto and vu0_resize_slot              6 (and a frame 16 bytes too large)
 *   vu0_cross_onto_slot with the sum's ACC in LO    6, with Q in HI 6 or 24
 *   vu0_cross_onto_slot and vu0_resize_at           18; twelve other vu0_resize_* helpers 18 to 491
 * func_L41_00416798.
 */
static __inline__ void vu0_cross_onto_slot(vu0_q *v, vu0_q a) {
    vu0_q saved[2];

    __asm__("vopmula.xyz ACC, %1, %2" : "=m"(saved[1]) : "j"(a), "j"(*v));
    __asm__("vopmsub.xyz %0, %0, %3" : "=j"(*v) : "m"(saved[1]), "0"(*v), "j"(a));
}

static __inline__ vu0_q vu0_resize_slot(vu0_q v, f32 length) {
    vu0_q weight = vu0_ones();
    vu0_q r, scale, sum;
    vu0_q saved[2];
    s32 bits, word;

    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));
    r = v;
    sum = vu0_sum_slot_xyz(vu0_mul(r, r), weight, &saved[1]);
    saved[0] = sum;
    __asm__("vrsqrt Q, %1x, %2x" : "=m"(saved[1]) : "j"(scale), "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "m"(saved[1]));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v), "m"(saved[1]));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/*
 * vu0_normalize_line(unit): vu0_normalize with vrsqrt, the store of the sum and its test on one source line, as vu0_resize_line is
 * to vu0_resize_copy: with @divpad one nop in front of vrsqrt where vu0_normalize gives two.
 * SN 2.95.3, func_L05_004D6DC0 (12804 bytes), at its path: this helper 0; vu0_normalize, vu0_normalize_slot and
 * vu0_normalize_by 4 bytes long, vu0_normalize_in 8, vu0_normalize_over 12.
 * func_L05_004D6DC0.
 */
static __inline__ void vu0_normalize_line(vu0_q *unit) {
    vu0_q saved[2], sum, r;
    s32 bits, acc, q;

    sum = vu0_sum_acc(vu0_mul(*unit, *unit), vu0_ones(), acc);
    /* one source line: a new line here gives vrsqrt a second nop */
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum)); saved[0] = sum; bits = vu0_low_word(sum); if (bits) {
        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
        *unit = r;
    } else {
        vu0_q zero;

        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        *unit = saved[1] = zero;
    }
}

/*
 * vu0_turn4_row_hi(v, x, y, z, w, acc): vu0_turn4_row with the caller's ACC variable in HI, for two turns that share one acc behind
 * calls of 0xC60: the last call then has one dependent more in sched2 and goes in front of a mtc1 of the same priority.
 * vu0_turn4_hi has an ACC of its own each time: two of them mix (mfhi, mthi).
 * SN 2.95.3, func_00523B40 (US): this helper 0; vu0_turn4_row 4 bytes (mtc1 $v1, $f7 one place early).
 * func_00523B40.
 */
#define vu0_turn4_row_hi(v, x, y, z, w, acc)                                              \
    __extension__({                                                                      \
        vu0_q r_;                                                                        \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=h"(acc) : "j"(x), "j"(v));                \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=h"(acc) : "0"(acc), "j"(y), "j"(v));     \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=h"(acc) : "0"(acc), "j"(z), "j"(v));     \
        __asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r_) : "h"(acc), "j"(w), "j"(v));        \
        r_;                                                                              \
    })

/*
 * vu0_load_pair_field(lo, hi): vu0_load_pair whose second word is a value, an f32 or s32 parameter or local that plain C has just read
 * from memory: a field of an array element (targets->y[i]). vu0_load_pair takes the memory itself, and its address stays as it is
 * expanded, targets + 32 + i * 4 in a register; combine folds an address only while it is the address of a plain load. "m#r": the
 * operand may be a register up to combine (the letters behind # count for the check of an asm, not for reload), and combine puts the
 * load with its folded address, 32(targets + i * 4), into the asm. hi must be used only here. "X" in place of "r" takes an
 * address that is no address and fails in reload ("impossible register constraint").
 *
 * SN 2.95.3, func_L01_0056EE18 (1076 bytes), points of the text score, 0 = exact:
 *   this helper                               0
 *   vu0_pair_mixed(x, y)                     26 (other registers, the loads far from the pextlw)
 *   vu0_load_pair(targets->x[i], targets->y[i])  199 with a pointer for x; addiu of 32 in a register of its own
 * func_L01_0056EE18.
 */
#define vu0_load_pair_field(lo, hi)                                      \
    __extension__({                                                      \
        vu0_q pair_;                                                     \
        s32 hi_, lo_;                                                    \
        __asm__("lw %1, %4\n\tlw %2, %3\n\tpextlw %0, %1, %2"            \
                : "=r"(pair_), "=&r"(hi_), "=&r"(lo_) : "m"(lo), "m#r"(hi)); \
        pair_;                                                           \
    })

/*
 * vu0_turn_rows_self(v, x, y, z, acc): vu0_turn_self with the rows by value and the caller's ACC variable; v itself is turned.
 * SN 2.95.3, func_L04_0049A540 (8792 bytes), points of the listing: this helper 0, vu0_turn_rows_acc 10, vu0_turn4_row with
 * vu0_unit_r() 127.
 * func_L04_0049A540.
 */
#define vu0_turn_rows_self(v, x, y, z, acc)                                           \
    {                                                                                 \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v));             \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v));  \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v));  \
        __asm__("vmaddw.xyzw %0, $vf0, %1w" : "=j"(v) : "j"(v), "l"(acc));            \
    }

/*
 * vu0_set_xyz_here(v, xyz): vu0_set_xyz in the variable itself, not through a parameter: v must be a plain local.
 * SN 2.95.3, func_L04_0049A540, points: this helper 0, vu0_set_xyz 234.
 * func_L04_0049A540.
 */
#define vu0_set_xyz_here(v, xyz) __asm__("vmove.xyz %0, %1" : "+j"(v) : "j"(xyz))

/*
 * vu0_lerp_hi(a, b, t): vu0_lerp_xyz with ACC in HI instead of LO. For a lerp in a loop that also has `base + i * size` with a base
 * kept in a register: GCC wants that base in LO (mult adds to it), global-alloc gives it LO when no ACC variable of the loop sits there,
 * reload then needs LO for the mult itself, takes it away again and gives the base the last free saved register. On the disc it is
 * there: $s5, a copy of $s4, behind all parameters. With ACC in LO the base gets $t8 and everything behind it moves. The sums of the
 * same loop take vu0_sum_slot_xyz for the same reason.
 *
 * SN 2.95.3, func_L01_003CE3A8 (1212 bytes): this helper 0, vu0_lerp_xyz 43 bytes.
 * func_L01_003CE3A8.
 */
static __inline__ vu0_q vu0_lerp_hi(vu0_q a, vu0_q b, vu0_q t) {
    s32 acc;

    __asm__("vaddax.xyz ACC, %1, $vf0x" : "=h"(acc) : "j"(a));
    __asm__("vmsubax.xyz ACC, %2, %3x" : "=h"(acc) : "0"(acc), "j"(a), "j"(t));
    __asm__("vmaddx.xyz %0, %2, %3x" : "+j"(a) : "h"(acc), "j"(b), "j"(t));
    return a;
}

/*
 * vu0_w_quad(v): the w lane as the x lane of a general register, vec_w without its mtc1 (`pcpyud t, v, v; prot3w r, t`, both 128 bits). vec_w_word
 * gives the same two instructions as a 32-bit value. vec_x(vu0_w_quad(v)) is vec_w in two asms: the function has one insn more when registers are
 * given out, the code is the same. SN 2.95.3, func_L01_003CA6E0 (1700 bytes), differing bytes: this helper 0, vec_w 4 (two saved float registers
 * exchanged), vec_x(vec_w_word(v)) 8 bytes long.
 * func_L01_003CA6E0.
 */
static __inline__ vu0_q vu0_w_quad(vu0_q v) {
    vu0_q upper, w;

    __asm__("pcpyud %0, %2, %2\n\tprot3w %1, %0" : "=&r"(upper), "=r"(w) : "r"(v));
    return w;
}

/*
 * vu0_normalize_if(unit, kept): vu0_normalize whose vector counts as zero when kept is 0. With kept a variable that is 1 before the
 * loop, gcse still sees the test and ends the block of the sum in front of it: the ones that a later dot product shares with this
 * sum are then made before the line of `if (bits)` (vmaxw; beqz; nop). The test itself leaves no code.
 * SN 2.95.3, func_0043EDB0 (1012 bytes), only this helper changed: this helper 0; vu0_normalize, vu0_normalize_line,
 * vu0_normalize_slot and vu0_normalize_sum 4 bytes short; vu0_normalize_in 12 bytes long.
 * func_0043EDB0.
 */
static __inline__ void vu0_normalize_if(vu0_q *unit, s32 kept) {
    vu0_q saved[2], sum;
    s32 bits, acc, q;

    sum = vu0_sum_acc(vu0_mul(*unit, *unit), vu0_ones(), acc);
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
    /* FAKEMATCH: a test that leaves no code; its label splits the block for gcse (see above). */
    if (!kept) {
        sum = 0;
    }
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        vu0_q r;

        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
        *unit = r;
    } else {
        vu0_q zero;

        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        *unit = saved[1] = zero;
    }
}

/*
 * vu0_quad_x(v), vu0_quad_y(v): the twins of vu0_quad_z for x and y: `mtc1 v, f` and `prot3w t, v; mtc1 t, f` with the free general
 * register that vu0_quad_z leaves out in front of its temporary. The scratch does nothing (no instruction names it).
 *
 * Why the scratch is there: func_L15_00501440 reads the three lanes of one vector in three equal statements (lane + random), and all three
 * leave $v0 out ($v1 is the temporary of y and z). For x the scratch also shows in the order: it lives over no call, so sched.c ties the
 * mtc1 to the call in front of it (5014A4, behind the jal of 50149C); without it the mtc1 goes up into the block before the call. It is
 * also why the lanes are read again although vec_x / vec_y of the same vector stand in front: another asm, so cse does not join them.
 * SN 2.95.3, func_L15_00501440 (816 bytes), only these reads changed, differing words:
 *   these helpers                         0
 *   vec_x, vec_y                       size (12 bytes short: joined with the reads in front)
 *   vec_x_here, y as a macro too         34
 *   vec_x_once                           34
 *   quad_x, y as a macro without spare    2
 *   (s32)v or a union for x            size
 * func_L15_00501440.
 */
static __inline__ f32 vu0_quad_x(vu0_q v) {
    f32 r;
    vu0_q spare;

    __asm__("mtc1 %2, %0" : "=f"(r), "=&r"(spare) : "r"(v));
    return r;
}

static __inline__ f32 vu0_quad_y(vu0_q v) {
    f32 r;
    vu0_q spare, t;

    __asm__("prot3w %1, %3\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t), "=&r"(spare) : "r"(v));
    return r;
}

/*
 * vu0_resize_xy_into(r, v, length): vu0_resize_into over x and y: the result is written into the caller's variable; z and w keep what r had.
 * SN 2.95.3, func_0051E1B8 (3196 bytes, two sites), only this helper changed:
 *   this helper                                          0
 *   vu0_resize_xy, vu0_resize_copy_xy, .._copy_xy_mul   size (a vmove more at each site)
 * func_0051E1B8.
 */
#define vu0_resize_xy_into(r, v, length)                                                 \
    {                                                                                    \
        vu0_q v_ = (v), sum_, out_;                                                      \
        vu0_q saved_[2];                                                                 \
        s32 bits_, state_;                                                               \
        vu0_resize_begin(&v_, length, vu0_sum_xy(vu0_mul(out_, out_)), r, out_, sum_, state_); \
        saved_[0] = sum_;                                                                \
        __asm__("qmfc2.ni %0, %1" : "=r"(bits_) : "j"(sum_));                            \
        if (bits_) {                                                                     \
            __asm__("vwaitq" : : "h"(state_));                                           \
            __asm__("vmulq.xy %0, %0, Q" : "=j"(r) : "0"(v_));                           \
        } else {                                                                         \
            __asm__("vsub.xy %0, $vf0, $vf0" : "+j"(r));                                 \
        }                                                                                \
    }

/*
 * vu0_sum_onto(v, products, weight, acc): vu0_sum_acc whose result goes into the x of v. vmaddz.x leaves y, z and w of its destination
 * as they are, so v is read too: it lives while the products live, and the products take the next register (v $vf1, products $vf2, ones
 * $vf3, as on the disc; with vu0_sum_acc the products take $vf1).
 * func_0048E670.
 */
#define vu0_sum_onto(v, products, weight, acc)                                                      \
    {                                                                                               \
        __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(products));                               \
        __asm__("vmaddz.x %0, %2, %3z" : "=j"(v) : "0"(v), "j"(weight), "j"(products), "l"(acc));   \
    }

/*
 * vu0_read_x_again(v): vu0_read_x, never joined with an earlier read of the same vector.
 * FAKEMATCH: the disc reads the same register twice, once for a test and once more to keep the value (48E834 and 48E854, 48E8EC and
 * 48E910); cse joins two plain reads. The asm is volatile, no memory is. At most two uses in a function.
 * func_0048E670 (916 bytes, exact with it).
 */
static __inline__ f32 vu0_read_x_again(vu0_q v) {
    f32 x;
    vu0_q bits;

    /* FAKEMATCH: volatile only keeps cse from joining this read with the one before; see above. */
    __asm__ __volatile__("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits) : "j"(v));
    return x;
}

/*
 * vu0_sum(a, b): the sum of two vectors, four lanes, in a register of its own (vu0_add changes its first operand in place).
 * vu0_xy_const_pair(x_word, y_word): vu0_xy_const_q with the pair as a 64-bit value: it then ranks behind a quadword pair for the first free register.
 * US listings (each function name once): vadd.xyzw into a register that is neither operand, first operand not vf0: 30 sites in 11 functions (func_00436C60,
 * func_0046EE30, func_004DDE28, func_004E4000, func_004FE228, func_L00_00598200 ..). `li x; li 0; pextlw zero,x` as one pair: 11 sites in 9 functions.
 * SN 2.95.3, func_L01_00531AD8 (988 bytes), tested 2026-12-25, only the helper changed, points of the text (21 = exact): vu0_sum 21, vu0_add 72;
 *   vu0_xy_const_pair 21, vu0_pair_const 37, vu0_pair_const_q 39, vu0_xy_const 41, (u64)vu0_xy_const_q 87, s32 scratches 39.
 * func_L01_00531AD8.
 */
static __inline__ vu0_q vu0_sum(vu0_q a, vu0_q b) {
    vu0_q r;

    __asm__("vadd.xyzw %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

#define vu0_xy_const_pair(x_word, y_word)                                 \
    __extension__({                                                       \
        u64 pair_;                                                        \
        vu0_q x_, y_;                                                     \
        __asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %1, %0"             \
                : "=r"(x_), "=r"(y_), "=r"(pair_)                         \
                : "i"(x_word), "i"(y_word));                              \
        pair_;                                                            \
    })

/*
 * vu0_resize_own_line(v, length): vu0_resize_own with its mfc1 on the source line of qmtc2, copy and vrsqrt. With @divpad ps2eeas puts a nop
 * in front of vrsqrt when qmtc2 is the first instruction of its line; here mfc1 is, so there is none: `mfc1; qmtc2; vrsqrt; beq; vmove`.
 *
 * US listings (each function name once): that run of five 11 times in 7 functions (func_L00_0061A860, func_L01_0040ECC0, func_0052D598,
 * func_00436590, func_L01_00483578, func_L15_004DEF50, func_L41_003E2260). That counts the disc's form; other helpers may give it too.
 *
 * SN 2.95.3, tested 2026-12-25 in func_L15_004DEF50, only this call changed:
 *   this helper        0
 *   vu0_resize_own     size (1628, one nop)
 *   vu0_resize_line    size (1620)
 *   vu0_resize_copy    size (1620)
 * func_L15_004DEF50.
 */
static __inline__ vu0_q vu0_resize_own_line(vu0_q v, f32 length) {
    vu0_q out, r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits, word, acc, q;

    weight = vu0_ones();
    product = vu0_mul(v, v);
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length)); __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); r = v; __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r), "h"(q));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(v));
    }
    return out;
}

/*
 * vu0_c60_apart_out(angle, vf15): vu0_c60_apart whose call has vf15 as an output too, as vu0_call_c60 has it. The program
 * leaves its result there: its last instruction, in the delay slot of the E bit, is vmadd.xyzw vf15, vf28, vf18 (executable,
 * microprogram loaded at 0x162, entry 0x18C = 0xC60 / 8). As an input only, the first scheduler takes the call too early.
 *
 * SN 2.95.3, tested 2026-12-25, func_L01_0047CD30 (1452 bytes), only this macro changed, differing bytes:
 *   this helper                                        0
 *   vu0_call_c60, vu0_c60_free_acc, vu0_c60_out_acc   15
 *   vu0_c60_apart, vu0_c60_apart_acc                 321
 *   vu0_c60_acc                                      329
 * func_L01_0047CD30.
 */
#define vu0_c60_apart_out(angle, vf15)                                       \
    __extension__({                                                          \
        vu0_q angle_, lanes_;                                                \
        __asm__("mfc1 %0, %1" : "=r"(angle_) : "f"(angle));                  \
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(angle_) : "vf15");   \
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15"                         \
                : "=r"(lanes_), "=h"(vf15) : "h"(vf15) : "vf15", "lo");      \
        lanes_;                                                              \
    })

/*
 * vu0_w_bits_q(word): vu0_w_bits with the shifted word as a quadword, as vu0_pair_const_q is to vu0_pair_const. local-alloc
 * ranks a register by references * size / life: as 64 bits the shifted word is served behind a quadword constant of the next
 * lane (`li $a0, 0` for z), as 128 bits in front of it. The code is the same three instructions.
 * SN 2.95.3, tested 2026-12-25, func_L01_00482370 (724 bytes), two sites: this macro 0 bytes, vu0_w_bits 57 bytes (z and the
 * word's registers exchanged), pcpyld_asm(word, 0) +4 bytes, __builtin_pcpyld(word, 0) a por more.
 * func_L01_00482370.
 */
#define vu0_w_bits_q(word)                                \
    __extension__({                                       \
        vu0_q zw_, v_;                                    \
        s32 bits_;                                        \
        __asm__("li %0, %2\n\tdsll32 %1, %0, 0"           \
                : "=r"(bits_), "=r"(zw_) : "i"(word));    \
        __asm__("pcpyld %0, %1, $0" : "=r"(v_) : "r"(zw_)); \
        v_;                                               \
    })

/*
 * vu0_spin_back_own(v, q): vu0_spin_back with the result in a variable of its own, tied to v in the last vopmsub. The compiler then copies
 * v (`vmove vf2,vf6`) and reads v itself in the five steps before, as on the disc, where vu0_spin_back copies v in front of the first
 * step and works on the copy.
 *
 * US listings (each function name once): 101 turns back, 12 with the result in another register than the vector.
 *
 * SN 2.95.3, func_L01_0063ACA8 (576 bytes), tested 2026-12-25, the same C with only this body changed, points of the aligned listing:
 *   this helper                                              0
 *   the last vopmsub also writes acc ("+l")                 16
 *   vu0_spin_back(in, ..), into *out                        52
 *   vu0_spin_back or _acc of a copy made in front of it     51
 *   vu0_spin_back of a copy made before the quaternion      18
 * func_L01_0063ACA8.
 */
static __inline__ vu0_q vu0_spin_back_own(vu0_q v, vu0_q q) {
    vu0_q t, r;
    s32 acc;

    __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(q), "j"(v));
    __asm__("vmsubaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(v), "j"(q));
    __asm__("vopmsub.xyz %0, %2, %3" : "=j"(t), "+l"(acc) : "j"(v), "j"(q));
    __asm__("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q), "j"(t));
    __asm__("vmaddaw.xyz ACC, %1, $vf0w" : "+l"(acc) : "j"(v));
    __asm__("vopmsub.xyz %0, %1, %2" : "=j"(r) : "j"(t), "j"(q), "l"(acc), "0"(v));
    return r;
}

/*
 * vu0_resize_if(v, length, whole): vu0_resize_at with Q in the slot saved[1] and a marked test of whole that leaves no code. whole is a
 * local of the caller, set to 1 right in front of each call (a constant inside the inline is folded by integrate.c, too early): cse1 folds
 * the test but ends its block at the label, so the ones of a dot product in front of the call and the ones of the resize stay two
 * expressions; in a loop they are hoisted into two registers ($vf9, $vf12), behind a loop the second vmaxw is made again.
 * It is to a resize what vu0_normalize_if is to a normalize. An if without else, or with two arms of one set each, does not part them;
 * do { } while (0) does, but is a barrier for sched1. Slot: r counts once at vmulq, and sched1 keeps vrsqrt behind the insn in front.
 * SN 2.95.3, func_L00_0061D4E8 (1160 bytes), differing words, only this helper changed: this helper 0; Q in HI (clobbered or read
 * by vmulq) 14 more; vmulq with Q as a second output 27 more; vu0_resize_at 4 to 8 bytes short.
 * func_L00_0061D4E8.
 */
static __inline__ vu0_q vu0_resize_if(const vu0_q *v, f32 length, s32 whole) {
    vu0_q out, r, sum, scale;
    vu0_q saved[2];
    s32 bits, word;

    r = *v;
    /*
     * FAKEMATCH: a test that leaves no code. Its label stands between the ones of the dot product in front of the call and the ones
     * below while cse1 runs, so cse1 does not join the two; the loop then keeps both in registers ($vf9 and $vf12), as on the disc.
     */
    if (whole) {
        __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
        __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));
    } else {
        scale = 0;
    }
    out = r;
    sum = vu0_sum_lo_xyz(vu0_mul(out, out), vu0_ones());
    __asm__("vrsqrt Q, %1x, %2x" : "=m"(saved[1]) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "m"(saved[1]));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r), "m"(saved[1]) : "hi");
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

/*
 * vu0_turn_onto_acc(v, m, origin, acc): vu0_turn_onto with the caller's s32 acc, for a turn between other steps that use ACC (a
 * vu0_sum_acc, another turn). The rows are read where they are used, and the result takes the origin's register.
 * SN 2.95.3, func_L01_0044A180 (2296 bytes, four uses), the same C with only this step changed, differing bytes:
 *   this helper          0
 *   vu0_turn_point_acc   79 (all three rows are loaded in front of the first step)
 *   vu0_turn_onto        323 (an ACC of its own: the chains are ordered in another way)
 */
#define vu0_turn_onto_acc(v, m, origin, acc)                                                    \
    __extension__({                                                                         \
        const vu0_q *m_ = (m);                                                              \
        vu0_q v_ = (v), r_ = (origin);                                                      \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m_[0]), "j"(v_));              \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m_[1]), "j"(v_));   \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m_[2]), "j"(v_));   \
        __asm__("vmaddw.xyzw %0, %0, $vf0w" : "+j"(r_) : "l"(acc));                         \
        r_;                                                                                 \
    })

/*
 * vu0_float_to(v, value): vu0_float_x (the same daddu) written straight into a vector variable of the caller, so that this variable is
 * the output itself; through vu0_float_x cse replaces the caller's variable by the helper's own x.
 * SN 2.95.3, func_0042B4F0 (528 bytes), only this step changed: this helper 0; vu0_float_x 4 bytes short; vu0_from_float 4 words.
 */
#define vu0_float_to(v, value) __asm__("move %0, %1" : "=r"(v) : "r"((f32)(value)))

/*
 * vu0_spin_back_dead(v, q): vu0_spin_back whose result nobody reads: the first five steps are on the disc, the last vopmsub is not.
 * ACC is no operand, so the steps stay although nothing uses them, and the arguments of the next call that are set behind them stay behind.
 * SN 2.95.3, func_L15_004DF920 (1176 bytes): this 0; with ACC as an operand and an output in memory (as in vu0_turn_dead) 8 bytes:
 * lwc1 and li.s of the angle exchanged. The twin of vu0_turn_dead and vu0_lerp_dead.
 */
static __inline__ void vu0_spin_back_dead(vu0_q v, vu0_q q) {
    vu0_q t;

    __asm__("vopmula.xyz ACC, %0, %1" : : "j"(q), "j"(v));
    __asm__("vmsubaw.xyz ACC, %0, %1w" : : "j"(v), "j"(q));
    __asm__("vopmsub.xyz %0, %1, %2" : "=j"(t) : "j"(v), "j"(q));
    __asm__("vopmula.xyz ACC, %0, %1" : : "j"(q), "j"(t));
    __asm__("vmaddaw.xyz ACC, %0, $vf0w" : : "j"(v));
}

/*
 * vu0_sum_give_ones(products, &ones), vu0_resize_copy_ones(v, length, &ones): vu0_sum_own_ones and vu0_resize_copy_own that also give the
 * caller the vector of ones, for the next sum: `vmaxw vf3; vmove vf7, vf3; .. vmaddz.x vf3, vf3, ..; .. vmaddz.x vf1, vf7, ..` in a loop.
 * The register of the vmaxw is set twice, so loop.c leaves it in the loop. SN 2.95.3, func_L15_004DF920: a plain copy for vu0_copy is
 * joined with the sum's ones by cse (one vmove short).
 */
static __inline__ vu0_q vu0_sum_give_ones(vu0_q products, vu0_q *ones) {
    vu0_q sum;
    s32 acc;

    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(sum));
    *ones = vu0_copy(sum);
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(products));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(sum), "j"(products), "l"(acc));
    return sum;
}

static __inline__ vu0_q vu0_resize_copy_ones(vu0_q v, f32 length, vu0_q *ones) {
    vu0_q r, sum;
    vu0_q saved[2];
    s32 bits, q;

    vu0_resize_copy_begin(v, length, vu0_sum_give_ones(vu0_mul(r, r), ones), r, sum, q);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/*
 * vu0_scale_onto(v, scale): x, y and z of v times the x lane of scale, written
 * in v itself. A macro: the variable gets its copy from the caller, a store
 * stands between the copy and the product, and so loop.c sees two sets that do
 * not follow each other and leaves the product in the loop.
 *
 * SN 2.95.3, func_004295E0 (1544 bytes), tested 2026-12-25; cc1 text score
 * with only this step changed (this macro 39):
 *   the same as an inline by address      270
 *   vu0_scale_xyz, _apart_xyz, _here      450
 * With the last three the product of the second corner goes in front of the
 * loop. func_004295E0.
 */
#define vu0_scale_onto(v, scale) __asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(scale))

/*
 * vu0_turn4_row_self(v, x, y, z, w, acc): vu0_turn4_row with the result in the register of v (vmaddw.xyzw vfN, w, vfNw), and vu0_turn4_self
 * with the rows by value and the caller's ACC variable, for two turns in a row by one matrix.
 * SN 2.95.3, func_004E02C0 (544 bytes), only this step changed: this macro 0; vu0_turn4_row 2 words (another VF register);
 * vu0_turn4_self 576 bytes, vu0_turn4_self_acc 560 bytes (rows read from the frame).
 * func_004E02C0.
 */
#define vu0_turn4_row_self(v, x, y, z, w, acc)                                            \
    __extension__({                                                                      \
        vu0_q r_ = (v);                                                                  \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(r_));               \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(r_));    \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(r_));    \
        __asm__("vmaddw.xyzw %0, %2, %0w" : "+j"(r_) : "l"(acc), "j"(w));                \
        r_;                                                                              \
    })

/*
 * vu0_cross_onto_acc(v, a, acc): vu0_cross_onto (v = a x v, written over v) with the caller's ACC variable, the one that the resize behind
 * it uses. vu0_clear_done(r, state): the zero arm of a resize that is written out one step a line: vsub.xyz with a second output for Q's
 * stand-in, as vu0_resize_product has it. With one output only gcse's copy propagation puts the kept vector into this asm.
 * US listings (each function name once): `vopmsub.xyz vN, vN, vM` with a sum (vmaddz.x) and vrsqrt within 14 lines: 151 sites, 105 functions.
 * SN 2.95.3, func_L00_006B0B98 (1528 bytes), 6B0D48 and 6B0D9C, only the one step changed, bytes that differ:
 *   these two                                     0
 *   vu0_cross_acc                               101
 *   vu0_cross_onto, vu0_cross_xyz              size
 *   vu0_clear_xyz(r) for vu0_clear_done          93
 *   the same with vu0_copy and vu0_wait_times_q  16
 */
#define vu0_cross_onto_acc(v, a, acc)                                                      \
    {                                                                                      \
        __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(v));                   \
        __asm__("vopmsub.xyz %0, %0, %1" : "+j"(v) : "j"(a), "l"(acc));                    \
    }

/* The zero arm of a resize that is written out: x, y and z of r cleared, and Q is not used any more. */
#define vu0_clear_done(r, state) __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r), "=h"(state))

/*
 * vu0_scale_lit4(v, value): vu0_scale(v, vu0_lit_x(value)) whose constant is read by the very next instruction (four lanes, a result of
 * its own; vu0_scale_lit is xyz and in place). loop.c moves a constant out of a loop when threshold * savings * lifetime reaches the
 * loop's insns; behind vu0_scale's parameters the constant lives longer than one insn and goes in front of the loop.
 * SN 2.95.3, func_0046EE30 (428 bytes, three uses): this macro 0; vu0_scale(v, vu0_lit_x(value)) 440 bytes. No other site counted.
 */
#define vu0_scale_lit4(v, value)                                               \
    __extension__({                                                            \
        vu0_q v_ = (v), x_, r_;                                                \
        __asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value)));                 \
        __asm__("vmulx.xyzw %0, %1, %2x" : "=j"(r_) : "j"(v_), "j"(x_));       \
        r_;                                                                    \
    })

/*
 * vu0_c60_apart_fp(angle, vf15): vu0_c60_apart_out with $vf15 held in an f32 of the caller, in an FP register. For a call with an integer
 * multiply (i * size of a row) between its qmtc2.ni and its vcallms: mult writes LO and HI, so a vf15 in HI is saved around it, and a vf15 in
 * a VF register takes the register of the lanes. As an output of the call too (the program leaves its result there), vf15 does not die in
 * the call, so sched1 puts a load of the same priority (the axis) in front of the call.
 *
 * US listings (each function name once): a mult between the two in func_L41_00416380 and func_L01_00441AB0.
 *
 * SN 2.95.3, tested 2026-12-25, func_L41_00416380 (1048 bytes), only this call changed, differing bytes:
 *   this helper                                       0
 *   vf15 as an input of the call only                44
 *   the same with a vu0_q vf15 in "j"                13
 *   vu0_c60_apart, vu0_c60_apart_out, vu0_call_c60    size (1056)
 *   vu0_c60_apart_vf 44, vu0_call_c60_vf 52
 * func_L41_00416380.
 */
#define vu0_c60_apart_fp(angle, vf15)                                        \
    __extension__({                                                          \
        vu0_q angle_, lanes_;                                                \
        __asm__("mfc1 %0, %1" : "=r"(angle_) : "f"(angle));                  \
        __asm__("qmtc2.ni %1, $vf15" : "=f"(vf15) : "r"(angle_) : "vf15");   \
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15"                         \
                : "=r"(lanes_), "=f"(vf15) : "f"(vf15) : "vf15", "lo");      \
        lanes_;                                                              \
    })

/*
 * vu0_quad_words(lo, hi): vu0_pair_mixed by value: one pextlw of a word that C has loaded and a word that may be a literal
 * (the literal stays in the asm until reload, `daddu rN, $zero, $zero`). The scratches are early, as in vu0_z_and_zero.
 * US listings: (x, x, x, 0) of one word in memory, `pextlw` of a zero register and the word beside `pextlw` of the word twice:
 * func_L00_00592560 (14 levels) and func_L01_0059B0C0 (open).
 * SN 2.95.3, func_L00_00592560 (924 bytes), only this helper changed, points of the listing: this helper 0, plain "=r"
 * scratches 6, vu0_pair_mixed inside it 6, no scratch 8, "r" for the high word 45 (with scratches) and 36 (without).
 */
static __inline__ vu0_q vu0_quad_words(s32 lo, s32 hi) {
    vu0_q pair;
    s32 a, b;

    __asm__("pextlw %2, %3, %4" : "=&r"(a), "=&r"(b), "=r"(pair) : "r#iFm"(hi), "r"(lo));
    return pair;
}

/*
 * vu0_resize_at_open(v, length): vu0_resize_at with the sum stored before
 * vrsqrt starts, as vu0_resize_open_in has it for a vector by value.
 *
 * SN 2.95.3, func_L01_0045C960 (2940 bytes), tested 2026-12-25; cc1 text score
 * with only this step changed (6 = one instruction in another place):
 *   this helper                            0
 *   vu0_resize_at, vu0_resize_if           6
 *   vu0_resize_line                       18
 *   vu0_resize_at_slot, vu0_resize_slot   36, 48
 *   vu0_resize_at_open_in                562 (two slots of the caller)
 *   vu0_resize_open_in, _in              678
 *   vu0_resize_at_acc, _acc2             217
 * func_L01_0045C960.
 */
static __inline__ vu0_q vu0_resize_at_open(const vu0_q *v, f32 length) {
    vu0_q out, r, sum, weight, scale, product;
    vu0_q saved[2];
    s32 bits, q, word;

    weight = vu0_ones();
    r = *v;
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));
    out = r;
    product = vu0_mul(out, out);
    sum = vu0_sum_lo_xyz(product, weight);
    saved[0] = sum;
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

/*
 * vu0_turn4_slot(v, m, slot): vu0_turn4 with ACC in a slot of the caller, as
 * vu0_sum_slot_xyz has it: for a turn in a loop beside an integer mult that the
 * disc has between vmaddaz and vmaddw. With ACC in LO or HI the mult has to
 * wait for the turn. The slot may be that of the result.
 *
 * SN 2.95.3, func_L01_0045C960 (2940 bytes), tested 2026-12-25; cc1 text score
 * with only this step changed:
 *   this helper                                                     0
 *   vu0_turn4, _hi, vu0_turn4_row, _row_hi, vu0_turn_onto_acc      54
 *   vu0_turn4_self                                                 70
 *   vu0_turn4_acc                                                 259
 * func_L01_0045C960.
 */
static __inline__ vu0_q vu0_turn4_slot(vu0_q v, const vu0_q *m, vu0_q *slot) {
    vu0_q r;

    __asm__("vmulax.xyzw ACC, %1, %2x" : "=m"(*slot) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyzw ACC, %1, %2y" : "=m"(*slot) : "j"(m[1]), "j"(v), "m"(*slot));
    __asm__("vmaddaz.xyzw ACC, %1, %2z" : "=m"(*slot) : "j"(m[2]), "j"(v), "m"(*slot));
    __asm__("vmaddw.xyzw %0, %1, %2w" : "=j"(r) : "j"(m[3]), "j"(v), "m"(*slot));
    return r;
}

/*
 * vu0_quat_rows_by(rows, q, vf15, acc): vu0_quat_rows_held whose $vf15 is the caller's variable, so the program stays behind the sine and
 * cosine calls in front of it that share the variable.
 * SN 2.95.3, func_L01_00406F30 (3152 bytes), only this step changed: this macro 0, vu0_quat_rows_held 23 words.
 */
#define vu0_quat_rows_by(rows, q, vf15, acc)                                          \
    {                                                                          \
        register vu0_q x_ __asm__("vf27"); /* FAKEMATCH: register pin: the program's fixed result register */ \
        register vu0_q y_ __asm__("vf28"); /* FAKEMATCH: register pin: the same */ \
        register vu0_q z_ __asm__("vf29"); /* FAKEMATCH: register pin: the same */ \
        __asm__("vmove.xyzw $vf15, %1" : "=h"(vf15) : "j"(q) : "vf15");       \
        __asm__("vcallms 0xD28\n\tvnop"                                        \
                : "=l"(acc), "=j"(x_), "=j"(y_), "=j"(z_) : "h"(vf15));        \
        (rows)[0] = x_;                                                        \
        (rows)[1] = y_;                                                        \
        (rows)[2] = z_;                                                        \
    }

/*
 * vu0_c60_by_word(angle, word, vf15): vu0_c60_apart_out with the angle's word in the caller's variable (an s32).
 * func_L01_00406F30, where the word of the second call is not in the first free register.
 */
#define vu0_c60_by_word(angle, word, vf15)                                         \
    __extension__({                                                          \
        vu0_q lanes_;                                                        \
        __asm__("mfc1 %0, %1" : "=r"(word) : "f"(angle));                    \
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(word) : "vf15");     \
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15"                         \
                : "=r"(lanes_), "=h"(vf15) : "h"(vf15) : "vf15", "lo");      \
        lanes_;                                                              \
    })

/*
 * The turn of v by the quaternion q (q times the root of 2), back again: vu0_spin_back written over v, a variable of the caller,
 * in two steps of three instructions each. A step has two results, so gcse does not put the copied vector back in the place of v.
 */
#define vu0_spin_back_onto(v, q)                                                                                          \
    {                                                                                                                     \
        vu0_q q_ = (q), t_;                                                                                               \
        s32 acc_;                                                                                                         \
        __asm__("vopmula.xyz ACC, %2, %3\n\tvmsubaw.xyz ACC, %3, %2w\n\tvopmsub.xyz %0, %3, %2"                            \
                : "=j"(t_), "=l"(acc_) : "j"(q_), "j"(v));                                                                \
        __asm__("vopmula.xyz ACC, %3, %2\n\tvmaddaw.xyz ACC, %0, $vf0w\n\tvopmsub.xyz %0, %2, %3"                         \
                : "+j"(v), "+l"(acc_) : "j"(t_), "j"(q_));                                                                \
    }

/* a is added to v, a variable of the caller, in place (the twin of vu0_scale_onto): vu0_add_xyz returns a register of its own. */
#define vu0_add_onto(v, a) __asm__("vadd.xyz %0, %0, %1" : "+j"(v) : "j"(a))

/*
 * vu0_sqrt that gives back its Q in place of the root (which goes to saved[1]), and vu0_rsqrt_by over that same Q: a resize right behind a
 * root that nobody reads.
 */
static __inline__ s32 vu0_sqrt_state(vu0_q sum, vu0_q *saved) {
    vu0_q root;
    s32 q;

    saved[0] = sum;
    __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum));
    __asm__("vwaitq" : : "h"(q));
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "h"(q));
    saved[1] = root;
    return q;
}

#define vu0_rsqrt_on(length, sum, state) __asm__("vrsqrt Q, %1x, %2x" : "+h"(state) : "j"(length), "j"(sum))

/*
 * vu0_c60_apart_fp whose call is a step of ACC too, and vu0_spin_back_acc whose first vopmula reads ACC as well (what vu0_spin_on_acc is to
 * vu0_spin_acc): for one turn round an axis where the disc has the lanes of the call in $v1 beside the word of the root of 2 in $v0.
 */
#define vu0_c60_fp_acc(angle, vf15, acc)                                         \
    __extension__({                                                          \
        vu0_q angle_, lanes_;                                                \
        __asm__("mfc1 %0, %1" : "=r"(angle_) : "f"(angle));                  \
        __asm__("qmtc2.ni %1, $vf15" : "=f"(vf15) : "r"(angle_) : "vf15");   \
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15"                         \
                : "=r"(lanes_), "=f"(vf15), "=l"(acc) : "f"(vf15) : "vf15"); \
        lanes_;                                                              \
    })

#define vu0_spin_back_on_acc(v, q, acc)                                                 \
    __extension__({                                                                 \
        vu0_q v_ = (v), q_ = (q), t_;                                               \
        __asm__("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q_), "j"(v_));          \
        __asm__("vmsubaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(v_), "j"(q_));         \
        __asm__("vopmsub.xyz %0, %2, %3" : "=j"(t_), "+l"(acc) : "j"(v_), "j"(q_)); \
        __asm__("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q_), "j"(t_));          \
        __asm__("vmaddaw.xyz ACC, %1, $vf0w" : "+l"(acc) : "j"(v_));                \
        __asm__("vopmsub.xyz %0, %1, %2" : "+j"(v_) : "j"(t_), "j"(q_), "l"(acc));  \
        v_;                                                                         \
    })

/* vu0_root2_x() with the root in a variable of the caller, without the copy that a result of an inline leaves. */
#define vu0_root2_to(out) __asm__("qmtc2 %1, %0" : "=j"(out) : "r"(vu0_root2_word()))

/*
 * Three steps of a vector that is built lane by lane, each with the scratch outputs that its register choice shows (func_004863F0). SN 2.95.3,
 * that function with one step changed, points of the listing: these three 0, vu0_lit_x for vu0_lit_x_apart 2, vu0_w_bits_apart with one
 * scratch 6.
 * US listings (each function name once), sites whose instructions have this shape; the other helpers of the same step share it, so these are
 * upper limits: vu0_lane_w_from 21 in 17 functions (lwc1 of the fourth word of a vector stored on the stack), vu0_w_bits_apart 605 in 432
 * (dsll32 r, word, 0; pcpyld r, r, $zero), vu0_lit_x_apart 1,525 in 820 (a constant's lui into the register that qmtc2 reads).
 */
/* The w lane of a vector in memory. */
static __inline__ f32 vu0_lane_w_from(const vu0_q *v) {
    f32 r;

    __asm__("lwc1 %0, 12+%1" : "=f"(r) : "m"(*v));
    return r;
}

/* The quadword (0, 0, 0, w) of a float's word. The scratches a and b do nothing. */
static __inline__ vu0_q vu0_w_bits_apart(s32 word) {
    u64 zw;
    s32 a, b;

    __asm__("dsll32 %2, %3, 0" : "=&r"(a), "=&r"(b), "=r"(zw) : "r"(word));
    return vu0_upper(zw);
}

/* A constant for a vector's x. The scratch does nothing. */
#define vu0_lit_x_apart(value)                                            \
    __extension__({                                                       \
        vu0_q x_;                                                         \
        s32 a_;                                                           \
        __asm__("li.s %0, %2" : "=r"(x_), "=&r"(a_) : "F"((f32)(value))); \
        x_;                                                               \
    })

/*
 * vu0_sqrt_spent(sum, saved): vu0_sqrt_again whose vaddq says that Q is used up (an output, as at the vmulq of vu0_resize_own).
 * The state is then set twice, so loop.c leaves vsqrt in a loop although the sum does not change there, while the squares and
 * their sum go in front of it: `lq sum,slot; qmtc2; sq; nop; nop; vsqrt` at each pass.
 * SN 2.95.3, func_L01_00572EC8 (1688 bytes, two uses in a loop), only this helper changed:
 *   this helper                          0
 *   vu0_sqrt_r (q pinned to $0)          8 bytes short (the store on vsqrt's line: no nops), registers right
 *   vu0_sqrt_in_slot                     8 bytes short, 6 points
 *   vu0_sqrt, vu0_sqrt_again, vu0_root   vsqrt leaves the loop, about 200 points
 */
static __inline__ vu0_q vu0_sqrt_spent(vu0_q sum, vu0_q *saved) {
    vu0_q root;
    s32 q;

    saved[0] = sum;
    __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum));
    __asm__("vwaitq" : : "h"(q));
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root), "+h"(q));
    saved[1] = root;
    return root;
}

/*
 * vu0_sum_ones(products): a dot product's sum with its ones made in the same inline, one asm an instruction. The ones live two insns, not
 * four or five, so loop.c's test (threshold * savings * life >= insns of the loop) fails in its first pass and holds in the second: the vsub
 * of vu0_normalize is hoisted in front of the vmaxw, as on the disc.
 * SN 2.95.3, func_L01_003C8D28 (856 bytes), only this helper changed:
 *   this helper                       0
 *   vu0_sum_acc with vu0_ones()       12 bytes more
 *   vu0_sum_late_ones                 12 bytes more
 *   vu0_sum_own_ones                  4 bytes more
 */
static __inline__ vu0_q vu0_sum_ones(vu0_q products) {
    vu0_q ones, sum;
    s32 acc;

    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(ones));
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(products));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(ones), "j"(products), "l"(acc));
    return sum;
}

/*
 * vu0_sum_hi(v, weight): vu0_sum_lo_xyz with the variable that stands for ACC in HI, not in LO. No store to a slot stands in the way of a
 * load through a pointer, and an index that comes out of a mult (LO) keeps its rank in global-alloc.
 * vu0_normalize_in_hi(unit, saved): vu0_normalize_in with vu0_sum_hi. unit's slots are the caller's.
 *
 * US listings: the sites are those of vu0_sum_slot_xyz (4195 vadday.x / vmaddz.x pairs, 1491 with other instructions between).
 * SN 2.95.3, tested 2026-12-25, func_L00_005929A8 (1208 bytes), differing bytes with only the sum of the first dot changed:
 *   vu0_sum_hi 0; vu0_sum_slot_xyz 8 (vmul behind the lqc2 of the next vector); vu0_sum_acc 10 (six s registers rotate).
 * The normalize: vu0_normalize_in_hi 0; the same with vu0_sum_slot_xyz 0; vu0_normalize_in and vu0_normalize_apart differ (score 171 and 16,
 * exact is 6).
 * func_L00_005929A8.
 */
/* x + y + weight.x * z, with the variable that stands for ACC in HI. */
static __inline__ vu0_q vu0_sum_hi(vu0_q v, vu0_q weight) {
    vu0_q sum;
    s32 acc;

    __asm__("vadday.x ACC, %1, %1y" : "=h"(acc) : "j"(v));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "h"(acc));
    return sum;
}

/* vu0_normalize_in with ACC in HI: scales a vector to length one; a zero vector stays zero. */
static __inline__ void vu0_normalize_in_hi(vu0_q *unit, vu0_q *saved) {
    s32 bits, q;
    vu0_q sum = vu0_sum_hi(vu0_mul(*unit, *unit), vu0_ones());

    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        vu0_q r;

        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
        *unit = r;
    } else {
        vu0_q zero;

        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        *unit = saved[1] = zero;
    }
}

/*
 * Four helpers of func_L01_004F1258 (3608 bytes). All operands are real.
 * SN 2.95.3, that function with only the one step changed:
 *   these four                                              0
 *   vu0_resize_xy for vu0_resize_xy_same                    4 bytes more (qmtc2 behind the vaddy in sched1)
 *   vu0_set_z for vu0_set_z_onto                            24 bytes more
 *   vu0_sum_acc(vu0_mul(a, b), ones, acc) for vu0_dot_sum   24 bytes more
 *   vu0_read_x in place of vu0_read_x_to                    4 bytes more
 */

/*
 * vu0_resize_xy whose sum of squares stays in the register of the squares: `vmul r,v,v; vaddy.x r,r,ry` on one variable. A variable that is
 * set twice weighs more in the first scheduler, so the length's qmtc2 goes in front of the vaddy.
 */
static __inline__ vu0_q vu0_resize_xy_same(const vu0_q *v, f32 length) {
    vu0_q out, r, sum, scale;
    vu0_q saved[2];
    s32 bits, word, q;

    /* clang-format off */
    r = *v; __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length)); __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word)); out = r; sum = vu0_mul(out, out); __asm__("vaddy.x %0, %0, %0y" : "+j"(sum)); __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    /* clang-format on */
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xy %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r));
    } else {
        __asm__("vsub.xy %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

/* vu0_set_z in the caller's variable, in place. */
#define vu0_set_z_onto(v, z) __asm__("vaddx.z %0, $vf0, %1x" : "+j"(v) : "j"(z))

/* vu0_read_x straight into a variable of the caller, which may be set elsewhere too: the first scheduler then does not move the read up. */
#define vu0_read_x_to(x, v)                                                     \
    {                                                                           \
        vu0_q bits_;                                                            \
        __asm__("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits_) : "j"(v)); \
    }

/* The sum x + y + z of the products a * b in x, the product and its first step to ACC in one asm (vmul; vadday.x). */
static __inline__ vu0_q vu0_dot_sum(vu0_q a, vu0_q b, vu0_q ones) {
    vu0_q product, sum;
    s32 acc;

    __asm__("vmul.xyzw %0, %2, %3\n\tvadday.x ACC, %0, %0y" : "=j"(product), "=l"(acc) : "j"(a), "j"(b));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(ones), "j"(product), "l"(acc));
    return sum;
}

/*
 * vu0_cross_at_once(a, b): vu0_cross_xyz(b, a, b) as one asm. a is then read once, not twice, by flow's count: a reference count below 16
 * takes a vector's place behind another one in global-alloc (floor_log2(refs) * refs / life).
 * SN 2.95.3, func_00451938 (3164 bytes), its inner loop, only this helper changed: this one 0, vu0_cross_xyz 46 bytes ($vf5 and $vf6
 * exchanged throughout), the same asm without the untied "j"(b) 46 bytes.
 */
static __inline__ vu0_q vu0_cross_at_once(vu0_q a, vu0_q b) {
    vu0_q r;

    __asm__("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(r) : "j"(a), "j"(b), "0"(b));
    return r;
}

/*
 * vu0_resize_vmove(v, length) with vu0_sum_kept_xyz(products, weight).
 * SN 2.95.3, func_L00_0058CAF0 (224 bytes), only the sum changed: vu0_sum_kept_xyz 0, vu0_sum_lo_xyz with a plain copy 26 bytes,
 * vu0_sum_after 26 bytes, vu0_sum_scheduled_xyz 17 bytes, vu0_sum_xyz 228 bytes long.
 */
/* The sum of three products over ones that live on: both steps write ACC, so the sum goes behind a qmtc2 of the same
 * priority in sched1. */
static __inline__ vu0_q vu0_sum_kept_xyz(vu0_q products, vu0_q weight) {
    vu0_q sum;
    s32 acc;

    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(products));
    __asm__("vmaddz.x %0, %2, %3z" : "=j"(sum), "+l"(acc) : "j"(weight), "j"(products));
    return sum;
}

/* vu0_resize_copy with its first copy made by the vector unit (vmove as an asm, not the compiler's move): the copy then
 * takes a place of its own in sched1 and the ones stand behind the vector's last step. The length's two moves, the sum
 * and vrsqrt stand on one source line: one nop in front of vrsqrt with @divpad. */
static __inline__ vu0_q vu0_resize_vmove(vu0_q v, f32 length) {
    vu0_q weight, r, sum, scale;
    vu0_q saved[2];
    s32 bits, state, word;

    weight = vu0_ones();
    r = vu0_copy(v);
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length)); __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word)); sum = vu0_sum_kept_xyz(vu0_square(r), weight); __asm__("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(state));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/*
 * vu0_w_high(high, w) with vu0_upper(high): vu0_w_float in two steps. vu0_sum4_after(v, weight, acc, word, scale, high):
 * vu0_sum4_acc whose last step stands behind the qmtc2 of the length and the dsll32 of the w lane.
 *
 * US listings (each function name once): a dsll32 between the vadday.x and the vmaddw.x of a sum of four lanes at 3 sites in
 * 2 functions, func_0043F680 (2) and func_L01_003D7900 (1, matched without these helpers).
 * SN 2.95.3, func_0043F680 (564 bytes), only the one thing changed: these helpers 0; the empty asm without scale 21 bytes, without
 * word 30 bytes; without high 556 bytes long, no empty asm 560 bytes long; vu0_w_high as an inline that returns high 572 bytes long.
 */
/* The first step of vu0_w_float, for a caller that has work between the two: high = the float in the upper word of 64 bits. */
#define vu0_w_high(high, w)                                                 \
    {                                                                       \
        s32 a_;                                                             \
        __asm__("dsll32 %1, %2, 0" : "=&r"(a_), "=r"(high) : "r"(w));       \
    }

/* vu0_sum4_acc whose last step waits for the length of a resize (its word and its quadword) and for a vu0_w_high. */
#define vu0_sum4_after(v, weight, acc, word, scale, high)                                                       \
    __extension__({                                                                                             \
        vu0_q sum_, v_ = (v), weight_ = (weight);                                                               \
        __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_));                                                 \
        __asm__("vmaddaz.x ACC, %1, %2z" : "+l"(acc) : "j"(weight_), "j"(v_));                                  \
        /* FAKEMATCH: no instruction. sched1 gives this step and the qmtc2 of the length the same priority and  \
         * takes this one first, because its operands die in it; the weight is then reloaded into the register  \
         * of the length ($vf2), where the disc has the next one ($vf4). */                                     \
        __asm__("" : "+l"(acc), "+r"(high) : "j"(scale), "r"(word));                                            \
        __asm__("vmaddw.x %0, %1, %2w" : "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc));                         \
        sum_;                                                                                                   \
    })

/*
 * vu0_scale_to(out, v, scale): out = v with x, y and z times the x lane of scale, w as in v. vu0_scale_onto with the result in
 * another variable of the caller. v is named twice because the instruction reads it twice: x, y, z as the source, w as what the
 * target keeps.
 *
 * US listings (each function name once): 3,376 vmulx.xyz, 3,229 of them in place as here (target and source one register).
 * SN 2.95.3, func_L01_00446778 (208 bytes), only this step changed: this macro 0; vu0_scale_onto, vu0_scale_xyz,
 * vu0_scale_apart_xyz and vu0_axis_xyz 8 bytes at best (two VF registers exchanged: a tie of priority that one reference decides).
 */
#define vu0_scale_to(out, v, scale) __asm__("vmulx.xyz %0, %1, %2x" : "=j"(out) : "j"(v), "j"(scale), "0"(v))

/*
 * vu0_turn_xyz_by(v, x, y, z, acc): vu0_turn_xyz_acc with the three rows by value; the last step takes ACC in and gives it back, so
 * that the next turn that shares acc stays behind it.
 *
 * US listings (each function name once): vmulax.xyz to vmaddz.xyz at 181 sites in 68 functions (vu0_turn_xyz_acc).
 * SN 2.95.3, func_L05_004901C8 (3492 bytes, a turn followed by three vu0_turn_row in a loop), only this step changed: this macro 0
 * words, vu0_turn_xyz_acc 27, vu0_turn_rows_acc 3484 bytes (four lanes, no vmove.w).
 */
#define vu0_turn_xyz_by(v, x, y, z, acc)                                                            \
    __extension__({                                                                                 \
        vu0_q r_;                                                                                   \
        __asm__("vmove.w %0, $vf0" : "=j"(r_));                                                     \
        __asm__("vmulax.xyz ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v));                            \
        __asm__("vmadday.xyz ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v));                 \
        __asm__("vmaddz.xyz %0, %2, %3z" : "=j"(r_), "+l"(acc) : "j"(z), "j"(v), "0"(r_));          \
        r_;                                                                                         \
    })

/*
 * vec_z_by(v, t): vec_z with its scratch in t, a vu0_q variable of the caller, for a function that has to say where it lies.
 * The same two instructions as vec_z (703 sites in 390 functions). func_L05_004901C8; everywhere else use vec_z.
 */
#define vec_z_by(v, t)                                                                    \
    __extension__({                                                                       \
        f32 r_;                                                                           \
        __asm__("pextuw %1, $0, %2\n\tmtc1 %1, %0" : "=f"(r_), "=&r"(t) : "r"(v));        \
        r_;                                                                               \
    })

/*
 * vu0_sum_lo_spent(v, weight): vu0_sum_lo_xyz whose last step also gives ACC back. Nobody reads it, so LO ends its life there; without
 * that reorg takes LO as live behind the sum, and a branch whose slot could hold a mult becomes bnel.
 *
 * US listings (each function name once): vadday.x to vmaddz.x at 3,455 sites in 1,125 functions, this form and the others together.
 * SN 2.95.3, func_L00_0068CCE0 (1164 bytes, the sum in an inner loop), only the sum changed: this helper 0, vu0_sum_lo_xyz one
 * word (bnel for bne).
 */
static __inline__ vu0_q vu0_sum_lo_spent(vu0_q v, vu0_q weight) {
    vu0_q sum;
    s32 acc;

    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
    __asm__("vmaddz.x %0, %2, %3z" : "=j"(sum), "+l"(acc) : "j"(weight), "j"(v));
    return sum;
}

/*
 * vu0_pair_lit(lo, hi): vu0_pair_mixed as a doubleword, for vu0_pack, with early-clobber scratches. Each word is a float variable,
 * a float in memory or a literal.
 *
 * SN 2.95.3, func_L00_005E1E20 (6152 bytes, still open; five pairs of a float and a literal), only this macro changed: this macro
 * the right size, plain "=r" scratches 6164 bytes, vu0_pair_mixed (a quadword) 6204.
 */
#define vu0_pair_lit(lo, hi)                                                                          \
    __extension__({                                                                                   \
        u64 pair_;                                                                                    \
        s32 a_, b_;                                                                                   \
        __asm__("pextlw %2, %3, %4" : "=&r"(a_), "=&r"(b_), "=r"(pair_) : "r#iFm"(hi), "r#iFm"(lo));  \
        pair_;                                                                                        \
    })

/*
 * vu0_sum_flags(v, weight, acc, flags) and vu0_sum4_flags(..): the sum of x, y and z in the x lane, the second with vadday.xyzw in
 * front. vmaddz writes the MAC flags, and flags (an s32 of the function) stands for them, as acc does for ACC. For equal sums in a
 * row: they all write the same flags, so sched1 keeps them in source order.
 *
 * US listings (each function name once): vadday.xyzw to vmaddz.x at 6 sites in 2 functions, func_L00_005E1E20 and func_L01_0056E278.
 * SN 2.95.3, func_L00_005E1E20 (still open: two equal sums, then two equal dot products), differing words: with flags 180, without
 * 198. The first step is an inline: written in the macro itself the function is 6160 bytes long for 6152.
 */
static __inline__ s32 vu0_sum_start(vu0_q v) {
    s32 acc;

    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
    return acc;
}

static __inline__ s32 vu0_sum4_start(vu0_q v) {
    s32 acc;

    __asm__("vadday.xyzw ACC, %1, %1y" : "=l"(acc) : "j"(v));
    return acc;
}

#define vu0_sum_flags(v, weight, acc, flags)                                                                  \
    __extension__({                                                                                           \
        vu0_q sum_;                                                                                           \
        acc = vu0_sum_start(v);                                                                               \
        __asm__("vmaddz.x %0, %3, %4z" : "=j"(sum_), "=h"(flags) : "l"(acc), "j"(weight), "j"(v));            \
        sum_;                                                                                                 \
    })

#define vu0_sum4_flags(v, weight, acc, flags)                                                                 \
    __extension__({                                                                                           \
        vu0_q sum_;                                                                                           \
        acc = vu0_sum4_start(v);                                                                              \
        __asm__("vmaddz.x %0, %3, %4z" : "=j"(sum_), "=h"(flags) : "l"(acc), "j"(weight), "j"(v));            \
        sum_;                                                                                                 \
    })

/*
 * vu0_max_xyz(a, b), vu0_min_xyz(a, b): a with x, y and z kept above or below those of b. a is named twice because the instruction
 * reads it twice: x, y, z as a source, w as what the target keeps.
 *
 * US listings (each function name once), target and first source one register: vmax.xyz 6 of 13 sites, vmini.xyz 5 of 10.
 * SN 2.95.3, func_L00_005E1E20 (still open, both in a loop): these helpers give min and max the disc's VF registers, 180
 * words differ; a tied once ("+j") 217, each of the two one register too high.
 */
static __inline__ vu0_q vu0_max_xyz(vu0_q a, vu0_q b) {
    __asm__("vmax.xyz %0, %2, %3" : "=j"(a) : "0"(a), "j"(a), "j"(b));
    return a;
}

static __inline__ vu0_q vu0_min_xyz(vu0_q a, vu0_q b) {
    __asm__("vmini.xyz %0, %2, %3" : "=j"(a) : "0"(a), "j"(a), "j"(b));
    return a;
}


/*
 * vu0_c60_apart_in_fp(angle, vf15): vu0_c60_apart (vf15 an input of the call only) with $vf15 held in an f32 of the caller, in an FP
 * register, as in vu0_c60_apart_fp. For the first of two calls whose second is vu0_c60_apart_fp. In HI, a later reader of vf15 is also
 * tied to the next step that writes HI (vrsqrt's state): one dependent more, and sched2 takes it before an insn of the same priority.
 *
 * US listings (each function name once): 1,571 calls of 0xC60 in 583 functions; 72 calls have the word and the lanes in two registers.
 * SN 2.95.3, tested 2026-12-25, func_004EAFB8 (764 bytes), only the calls changed, differing bytes:
 *   this helper, then vu0_c60_apart_fp           0
 *   vu0_c60_apart_fp twice                      10
 *   vu0_c60_apart, then vu0_c60_apart_out        4
 * func_004EAFB8.
 */
#define vu0_c60_apart_in_fp(angle, vf15)                                     \
    __extension__({                                                          \
        vu0_q angle_, lanes_;                                                \
        __asm__("mfc1 %0, %1" : "=r"(angle_) : "f"(angle));                  \
        __asm__("qmtc2.ni %1, $vf15" : "=f"(vf15) : "r"(angle_) : "vf15");   \
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15"                         \
                : "=r"(lanes_) : "f"(vf15) : "vf15", "lo");                  \
        lanes_;                                                              \
    })

/*
 * vu0_w_const_int(high): vu0_w_const with the shifted word typed s32. The
 * widening to vu0_upper's u64 is a sign extension that prints no code but is
 * an insn of its own in both scheduling passes: one step between the dsll32
 * and the pcpyld. Take vu0_w_const first; this one where the lui stands
 * directly behind the pextlw of a vector and yours comes later.
 *
 * SN 2.95.3, tested 2026-12-25, func_L01_00485140 with only this body changed
 * in its second loop; differing words: this helper 0, vu0_w_const 97. The
 * same helper in its first loop too: 40 words wrong.
 */
static __inline__ vu0_q vu0_w_const_int(u16 high) {
    s32 upper;
    u32 bits;
    __asm__("lui %0, %2\n\tdsll32 %1, %0, 0"
            : "=r"(bits), "=r"(upper) : "i"((u32)high));
    return vu0_upper(upper);
}

/*
 * vu0_turn_xyz_w(v, m, acc): vu0_turn_xyz_acc whose result keeps the w of v itself, for a plane or a point that has its own w: the last
 * step is made in v's register, or in a copy of v, and has no vmove.w. v is named twice there because the instruction reads it twice.
 *
 * US listings (each function name once): vmulax.xyz to vmaddz.xyz at 181 sites in 68 functions (vu0_turn_xyz_acc).
 * SN 2.95.3, func_L00_005E1E20 (6152 bytes, 13 sites): exact with it.
 */
#define vu0_turn_xyz_w(v, m, acc)                                                                   \
    __extension__({                                                                                 \
        vu0_q v_ = (v), r_;                                                                         \
        __asm__("vmulax.xyz ACC, %1, %2x" : "=l"(acc) : "j"((m)[0]), "j"(v_));                      \
        __asm__("vmadday.xyz ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"((m)[1]), "j"(v_));           \
        __asm__("vmaddz.xyz %0, %2, %3z" : "=j"(r_) : "l"(acc), "j"((m)[2]), "j"(v_), "0"(v_));     \
        r_;                                                                                         \
    })

/*
 * The second step of a sum of x, y and z, in out (a variable of the caller), behind acc = vu0_sum_start(v) or vu0_sum4_start(v):
 *   vu0_sum_end(out, v, weight, acc)            the plain step
 *   vu0_sum_end_spent(out, v, weight, acc)      also gives ACC back, as vu0_sum_lo_spent does: of two equal sums in a row the second,
 *                                               so that sched1 keeps them in source order
 *   vu0_sum_end_to(out, v, weight, acc, kept)   gives ACC on in kept, a variable that is set only here, for a second sum of the same
 *                                               v that reads it (out, v, weight, kept): the step may then go in front of a load
 *
 * US listings (each function name once): vadday.x to vmaddz.x at 3,455 sites in 1,125 functions, with vadday.xyzw at 6 more in 2.
 * SN 2.95.3, func_L00_005E1E20 (6152 bytes: two equal sums, then two equal dot products): exact with the three.
 */
#define vu0_sum_end(out, v, weight, acc) \
    __asm__("vmaddz.x %0, %2, %3z" : "=j"(out) : "l"(acc), "j"(weight), "j"(v))
#define vu0_sum_end_spent(out, v, weight, acc) \
    __asm__("vmaddz.x %0, %2, %3z" : "=j"(out), "+l"(acc) : "j"(weight), "j"(v))
#define vu0_sum_end_to(out, v, weight, acc, kept) \
    __asm__("vmaddz.x %0, %3, %4z" : "=j"(out), "=l"(kept) : "1"(acc), "j"(weight), "j"(v))

/*
 * vu0_w_float_spent(w): vu0_w_float for a float whose word sits in a register that the shift uses up: the word is an output tied to the
 * float, so reload may give it a register that an early-clobber scratch keeps from an input. The scratch a does nothing.
 *
 * SN 2.95.3, PAL func_00486E28 (1560 bytes): exact with it; vu0_w_float leaves the word in $a3 for $a0.
 */
static __inline__ vu0_q vu0_w_float_spent(f32 w) {
    u64 zw;
    s32 word, a;

    __asm__("dsll32 %1, %0, 0" : "=r"(word), "=r"(zw), "=&r"(a) : "0"(w));
    return vu0_upper(zw);
}

#endif /* VU0_H */
