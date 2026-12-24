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
    __asm__("dsll32 %1, %2, 0" : "=r"(a), "=r"(zw) : "r"(w));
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
                : "=r"(pair_), "=&r"(hi_), "=&r"(lo_) : "m"(lo), "m"(hi)); \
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
    s32 a;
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
        __asm__("lw %1, %2\n\tpextlw %0, $0, %1"                         \
                : "=r"(pair_), "=r"(z_) : "m"(z));                       \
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

#endif /* VU0_H */
