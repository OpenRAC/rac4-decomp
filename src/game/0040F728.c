/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

typedef struct {
    s32 cap;
    s32 n;
    long *d;
} BigNum_40F728;

extern void func_00410468(void *);
extern void func_00410478(void *);
extern void *func_004033B0(s32);
extern void func_00403440(void *);
extern s32 func_00410830(void *, void *, void *);
extern s32 func_00410AF8(void *, void *, void *, void *);
extern s32 func_00413B10(void *);
extern s32 func_00410CF8(void *, void *, void *, void *, void *);
extern s32 func_0040F930(void *, s32, s32 *, s32, void *, void *, void *, void *, void *);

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
        table = func_004033B0(table_size * sizeof(BigNum_40F728));
        if (table == 0) {
            table_size = 0;
            status = 0x100;
            break;
        }
        for (i = 0; i < table_size; i++) {
            func_00410468(&table[i]);
        }
        status = func_00410830(base, modulus, table);
        if (status != 0) break;
        if (max_window != 1) {
            status = func_00410AF8(table, modulus, mont_const, &base_squared);
            if (status != 0) break;
            status = func_00413B10(ctx);
            if (status != 0) break;
            for (i = 1; i < table_size && 2 * i + 1 <= max_window; i++) {
                status = func_00410CF8(&table[i - 1], &base_squared, modulus, mont_const, &table[i]);
                if (status != 0) break;
            }
            if (status != 0) break;
        }
        status = func_0040F930(table, table_size, plan, plan_len, mont_const, &base_squared, modulus, result, ctx);
    } while (0);
    if (table != 0) {
        for (i = 0; i < table_size; i++) {
            func_00410478(&table[i]);
        }
        func_00403440(table);
    }
    func_00410478(&base_squared);
    return status;
}
