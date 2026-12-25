/* cflags: @ee296 -O2 -G0 */
#include "pal/resident_big_integer.h"
#include "names/pal/game.h"

extern s32 func_0040EA30__pal(ResidentBigInt *, ResidentBigInt *);
extern void func_00403308(void *, s32, s32);
extern s32 bigint_mod(ResidentBigInt *, ResidentBigInt *, ResidentBigInt *);
extern s32 bigint_mod_exp(ResidentBigInt *, ResidentBigInt *, ResidentBigInt *, ResidentBigInt *, s32);
extern s32 lib_malloc(s32);
extern s32 bigint_sub(ResidentBigInt *, ResidentBigInt *, ResidentBigInt *);
extern s32 bigint_mul(ResidentBigInt *, ResidentBigInt *, ResidentBigInt *);
extern s32 bigint_add_in_place(ResidentBigInt *, ResidentBigInt *);
extern s32 bigint_sub_with_signs(s32, s32, s32, s32, s32, s32 *);
extern s32 func_00413B10__pal(s32);
extern void lib_free(void *);

/* Runs a modular exponentiation split over several primes: prepares a partial result per prime
   (the first one in result) and recombines them with the coefficients. The first two primes and
   exponents are swapped for the duration. Returns 0 or an error. */
s32 func_0040FC30__pal(ResidentBigInt *input, s32 prime_count, ResidentBigInt *primes, ResidentBigInt *exponents, ResidentBigInt *coefficients, ResidentBigInt *result, s32 cancel) {
    ResidentBigInt product;
    ResidentBigInt work;
    s32 sign;
    ResidentBigInt **parts = 0;
    s32 error;
    s32 i;

    func_00410468(&work.capacity);
    func_00410468(&product.capacity);

    func_0040EA30__pal(primes, &primes[1]);
    func_0040EA30__pal(exponents, &exponents[1]);
    do {
        error = func_00413B10__pal(cancel);
        if (error != 0) {
            break;
        }
        parts = (ResidentBigInt **)lib_malloc(prime_count * 4);
        if (parts == 0) {
            error = 0x100;
            break;
        }
        func_00403308(parts, 0, prime_count * 4);
        for (i = 0; i < prime_count; i++) {
            if (i == 0) {
                parts[0] = result;
            } else {
                parts[i] = (ResidentBigInt *)lib_malloc(0xC);
                if (parts[i] == 0) {
                    error = 0x100;
                    break;
                }
                func_00410468((s32 *)parts[i]);
            }
            error = bigint_mod(input, &primes[i], &work);
            if (error != 0) {
                break;
            }
            error = bigint_mod_exp(&work, &exponents[i], &primes[i], parts[i], cancel);
            if (error != 0) {
                break;
            }
        }
        if (error != 0) {
            break;
        }
        error = bigint_copy(primes, &product);
        if (error != 0) {
            break;
        }
        for (i = 1; ; i++) {
            error = bigint_sub_with_signs((s32)parts[i], 1, (s32)parts[0], 1, (s32)&work, &sign);
            if (error != 0) {
                break;
            }
            if (sign < 0) {
                if (bigint_compare(&primes[i], &work) >= 0) {
                    error = bigint_sub(&primes[i], &work, parts[i]);
                    if (error != 0) {
                        break;
                    }
                } else {
                    error = bigint_mod(&work, &primes[i], parts[i]);
                    if (error != 0) {
                        break;
                    }
                    error = bigint_sub(&primes[i], parts[i], &work);
                    if (error != 0) {
                        break;
                    }
                    func_0040EA30__pal(&work, parts[i]);
                }
            } else {
                func_0040EA30__pal(&work, parts[i]);
            }
            error = bigint_mul(parts[i], &coefficients[i - 1], &work);
            if (error != 0) {
                break;
            }
            error = bigint_mod(&work, &primes[i], parts[i]);
            if (error != 0) {
                break;
            }
            if (bigint_mul(&product, parts[i], &work) != 0) {
                break;
            }
            if (bigint_add_in_place(&work, parts[0]) != 0) {
                break;
            }
            if (i >= prime_count - 1) {
                break;
            }
            error = bigint_mul(&product, &primes[i], &work);
            if (error != 0) {
                break;
            }
            error = func_0040EA30__pal(&product, &work);
            if (error != 0) {
                break;
            }
        }
    } while (0);
    if (parts != 0) {
        for (i = 1; i < prime_count; i++) {
            if (parts[i] != 0) {
                bigint_free(parts[i]);
                lib_free(parts[i]);
            }
        }
        lib_free(parts);
    }
    bigint_free(&work);
    bigint_free(&product);
    func_0040EA30__pal(primes, &primes[1]);
    func_0040EA30__pal(exponents, &exponents[1]);
    return error;
}
