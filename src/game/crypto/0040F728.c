/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct {
    s32 cap;
    s32 n;
    long *d;
} BigNum_40F728;

extern void func_00410468(void *);
extern void bigint_free(void *);
extern void *lib_malloc(s32);
extern void lib_free(void *);
extern s32 bigint_to_montgomery(void *, void *, void *);
extern s32 montgomery_square(void *, void *, void *, void *);
extern s32 cancel_check(void *);
extern s32 montgomery_multiply(void *, void *, void *, void *, void *);
extern s32 bigint_mod_exp_loop(void *, s32, s32 *, s32, void *, void *, void *, void *, void *);

/* Builds the table of odd powers of the base and runs the exponentiation loop over the planned windows. */
s32 func_0040F728(void *base, s32 *plan, s32 plan_len, s32 window_bits, s32 max_window, void *modulus, void *mont_const, void *result, void *ctx) {
    BigNum_40F728 base_squared;
    BigNum_40F728 *table;
    s32 table_size;
    s32 status;
    s32 i;

    func_00410468(&base_squared);
    do {
        table_size = 1 << (window_bits - 1);
        table = lib_malloc(table_size * sizeof(BigNum_40F728));
        if (table == 0) {
            table_size = 0;
            status = 0x100;
            break;
        }
        for (i = 0; i < table_size; i++) {
            func_00410468(&table[i]);
        }
        status = bigint_to_montgomery(base, modulus, table);
        if (status != 0) break;
        if (max_window != 1) {
            status = montgomery_square(table, modulus, mont_const, &base_squared);
            if (status != 0) break;
            status = cancel_check(ctx);
            if (status != 0) break;
            for (i = 1; i < table_size && 2 * i + 1 <= max_window; i++) {
                status = montgomery_multiply(&table[i - 1], &base_squared, modulus, mont_const, &table[i]);
                if (status != 0) break;
            }
            if (status != 0) break;
        }
        status = bigint_mod_exp_loop(table, table_size, plan, plan_len, mont_const, &base_squared, modulus, result, ctx);
    } while (0);
    if (table != 0) {
        for (i = 0; i < table_size; i++) {
            bigint_free(&table[i]);
        }
        lib_free(table);
    }
    bigint_free(&base_squared);
    return status;
}
