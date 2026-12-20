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
 * Transfer a live VF lane straight to COP1. Unlike vec_x (a GPR input),
 * the intermediate is scratch for a single VU-to-FPU transfer. There are
 * 1914 adjacent qmfc2/mtc1 pairs sharing the GPR on PAL 38a11e96.
 * With SN 2.95.3 -O2, vec_x reloads the value into a late scratch,
 * displacing the table cursor in both XY and XYZ minimum reductions
 * (6 differing bytes in each). Express the pair as a unit so the
 * allocator can see its lifetime. No register choice is specified.
 */
static __inline__ f32 vu0_read_x(vu0_q v) {
    f32 x;
    s32 bits;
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
 * The PAL catalogue has 399 qmtc2 from $zero in 82 functions. */
static __inline__ vu0_q vu0_zero(void) {
    vu0_q v;
    __asm__("qmtc2 $0, %0" : "=j"(v));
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
    __asm__("vaddy.x %0, %0, %0y" : "+j"(v));
    return v;
}

static __inline__ vu0_q vu0_sqrt_x(vu0_q *saved, vu0_q v) {
    vu0_q root;
    __asm__("vsqrt Q, %2x\n\tsqc2 %2, %1\n\tvwaitq\n\tvaddq.x %0, $vf0, Q" : "=j"(root), "=m"(*saved) : "j"(v));
    return root;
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
 * full-width rotation chains and 17 adjacent four-column transforms. */
static __inline__ vu0_q vu0_rotate_resident(vu0_q v, vu0_q x, vu0_q y, vu0_q z) {
    vu0_q result;
    __asm__("vmulax.xyzw ACC, %2, %1x\n\tvmadday.xyzw ACC, %3, %1y\n\tvmaddaz.xyzw ACC, %4, %1z\n\tvmaddw.xyzw %0, $vf0, %1w"
            : "=j"(result) : "j"(v), "j"(x), "j"(y), "j"(z));
    return result;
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
 */
static __inline__ vu0_q vu0_cross_xyz(vu0_q old, vu0_q a, vu0_q b) {
    __asm__("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1"
            : "+j"(old) : "j"(a), "j"(b));
    return old;
}

static __inline__ vu0_q vu0_lerp_xyz(vu0_q a, vu0_q b, vu0_q t) {
    __asm__("vaddax.xyz ACC, %0, $vf0x\n\tvmsubax.xyz ACC, %0, %2x\n\tvmaddx.xyz %0, %1, %2x"
            : "+j"(a) : "j"(b), "j"(t));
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
 * sites and 128 vsub.xy instructions. Plain C uses COP1 as for vu0_resize.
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
 */
static __inline__ vu0_q vu0_w_const(u16 high) {
    u64 zw;
    u32 bits;
    __asm__("lui %1, %2\n\tdsll32 %0, %1, 0"
            : "=r"(zw), "=r"(bits) : "i"((u32)high));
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

#endif /* VU0_H */
