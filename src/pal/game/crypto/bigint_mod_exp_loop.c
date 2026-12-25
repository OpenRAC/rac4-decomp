/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00511DB0. */
#include "common.h"
#include "names/pal/game.h"

typedef struct { s32 cap; s32 n; long *d; } S_00510EF0;
extern s32 func_00413B10__pal(void *);
extern s32 montgomery_square(void *, void *, void *, void *);
extern s32 montgomery_multiply(void *, void *, void *, void *, void *);
extern s32 bigint_from_montgomery(void *, void *, void *, void *);
typedef struct { s32 cap; s32 n; long *d; } S_00511DB0;
extern s32 bigint_copy(S_00510EF0 *, S_00510EF0 *);

/* Runs the window plan of a modular exponentiation: for each pair in tbl it squares that many
   times and multiplies by the chosen table entry, then converts out of Montgomery form. Polls
   the cancel record and returns 0 or an error. */
s32 bigint_mod_exp_loop(void *powers, s32 base_index, s32 *plan, s32 plan_count, void *mont_constant, void *work, void *modulus, void *result, void *cancel) {
    S_00511DB0 *table = powers;
    s32 error;
    s32 i;
    s32 squarings;
    s32 multiplier;
    s32 in_result;

    do {
        error = func_00413B10__pal(cancel);
        if (error != 0) break;
        error = bigint_copy((S_00510EF0 *)table, work);
        if (error != 0) break;
        squarings = plan[0];
        multiplier = plan[1];
        in_result = 0;
        for (i = 2;;) {
            error = func_00413B10__pal(cancel);
            if (error != 0) goto result;
            if (in_result == 1) {
                error = montgomery_square(result, modulus, mont_constant, work);
                if (error != 0) goto result;
                squarings--;
                in_result = 0;
            }
            while (squarings > 0) {
                error = montgomery_square(work, modulus, mont_constant, result);
                if (error != 0) break;
                squarings--;
                in_result = 1;
                if (squarings <= 0) break;
                error = montgomery_square(result, modulus, mont_constant, work);
                if (error != 0) break;
                squarings--;
                in_result = 0;
            }
            if (error != 0) goto result;
            if (multiplier != 0) {
                multiplier = (multiplier - 1) >> 1;
                if (in_result == 0) {
                    error = montgomery_multiply(&table[multiplier], work, modulus, mont_constant, result);
                    if (error != 0) goto result;
                    in_result = 1;
                } else {
                    error = montgomery_multiply(&table[multiplier], result, modulus, mont_constant, work);
                    if (error != 0) goto result;
                    in_result = 0;
                }
            }
            if (i >= plan_count) break;
            squarings = plan[i];
            multiplier = plan[i + 1];
            i += 2;
            if (squarings == 0) break;
        }
        if (error != 0) break;
        if (in_result == 0) {
            error = bigint_from_montgomery(work, modulus, mont_constant, result);
        } else {
            error = bigint_from_montgomery(result, modulus, mont_constant, work);
            if (error != 0) break;
            error = bigint_copy(work, result);
        }
    } while (0);
result:
    return error;
}
