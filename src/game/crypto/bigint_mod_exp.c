/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
typedef struct { s32 capacity; s32 count; u64 *words; } BigInt;
extern void mem_set_checked(void *, s32, s32);
extern void lib_free(void *);
extern s32 bigint_compare(BigInt *, BigInt *);
extern s32 bigint_bit_length(BigInt *);
extern s32 bigint_mod_exp_table_run(BigInt *, s32, s32, s32, s32, BigInt *, u64, BigInt *, s32);
extern s32 bigint_mod_exp_small(BigInt *, BigInt *, BigInt *, BigInt *, s32, s32);
extern s32 bigint_exp_window_plan(BigInt *, s32 *, s32 *, s32 *, s32 *);
extern s32 montgomery_constant(BigInt *, u64 *);
extern s32 cancel_check(s32);
/* Computes a to the power exponent modulo modulus into result with a sliding window over Montgomery arithmetic; an
   exponent of under two bits takes a short path. cancel is a cancel record. Returns 0, 0x108 when a
   is not below modulus, or an error. */
s32 bigint_mod_exp(BigInt *base, BigInt *exponent, BigInt *modulus, BigInt *result, s32 cancel) {
    s32 width;
    s32 plan;
    s32 plan_count;
    s32 max_window;
    u64 mont_constant;
    s32 error, bits;
    plan_count = 0;
    max_window = 0;
    plan = 0;
    for (;;) {
        error = cancel_check(cancel);
        if (error != 0) break;
        if (bigint_compare(base, modulus) >= 0) { error = 0x108; break; }
        bits = bigint_bit_length(exponent);
        if (bits < 2) {
            return bigint_mod_exp_small(base, exponent, modulus, result, bits, cancel);
        }
        error = montgomery_constant(modulus, &mont_constant);
        if (error != 0) break;
        error = bigint_exp_window_plan(exponent, &width, &plan, &plan_count, &max_window);
        if (error == 0) {
            error = bigint_mod_exp_table_run(base, plan, plan_count, width, max_window, modulus, mont_constant, result, cancel);
        }
        break;
    }
    if (plan != 0) {
        mem_set_checked((void *)plan, 0, plan_count * 4);
        lib_free((void *)plan);
    }
    return error;
}
