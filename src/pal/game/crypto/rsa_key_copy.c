/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00515778. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
    s32 prime_count;
    s32 *primes, *exponents, *coefficients;
} RsaKey;

typedef struct { u8 *data; s32 length; } ByteString;

typedef struct {
    ByteString f0, f8, f10;
    s32 prime_count;
    ByteString *primes, *prime_exponents, *coefficients;
} RsaPrivateKey;

extern void *lib_malloc(s32);
extern void lib_free(void *);
extern s32 crypto_pool_alloc(void *, void *, s32);
extern s32 entry_list_append(void *, void *, void *);
extern u8 rsa_private_key_id[];

s32 key_fields_copy_trimmed(u8 *dst, u8 *src, u8 *base, u8 **fields, u32 n, void *ctx);

/* Deep copies every field of a multi prime RSA private key into a new pool record, with leading
   zeros stripped, and registers it under the private key id. Returns 0, 0x206 when out of
   memory, or a copy error. */
s32 rsa_key_copy(void *pool, RsaKey *key) {
    RsaPrivateKey *source = (RsaPrivateKey *)key;
    RsaPrivateKey *copy = 0;
    ByteString **source_fields;
    ByteString **copy_fields = 0;
    s32 error;
    s32 field_count = source->prime_count * 3 + 2;
    s32 i, j, off;

    while ((error = 0x206, (source_fields = lib_malloc(field_count * 4)) != 0) && (copy_fields = lib_malloc(field_count * 4)) != 0
           && (error = crypto_pool_alloc(pool, &copy, 0x28)) == 0) {
        if ((error = crypto_pool_alloc(pool, &copy->primes, source->prime_count * 8)) != 0) break;
        if ((error = crypto_pool_alloc(pool, &copy->prime_exponents, source->prime_count * 8)) != 0) break;
        if ((error = crypto_pool_alloc(pool, &copy->coefficients, (source->prime_count - 1) << 3)) != 0) break;
        source_fields[0] = &source->f0;
        source_fields[1] = &source->f8;
        source_fields[2] = &source->f10;
        copy_fields[0] = &copy->f0;
        copy_fields[1] = &copy->f8;
        copy_fields[2] = &copy->f10;
        i = 3;
        j = 0;
        for (;;) {
            off = j * 8;
            source_fields[i] = (ByteString *)((u8 *)source->primes + off);
            copy_fields[i] = (ByteString *)((u8 *)copy->primes + off);
            source_fields[i + source->prime_count] = (ByteString *)((u8 *)source->prime_exponents + off);
            copy_fields[i + source->prime_count] = (ByteString *)((u8 *)copy->prime_exponents + off);
            if (j == source->prime_count - 1) break;
            source_fields[source->prime_count * 2 + i] = (ByteString *)((u8 *)source->coefficients + off);
            copy_fields[source->prime_count * 2 + i] = (ByteString *)((u8 *)copy->coefficients + off);
            i++;
            j++;
        }
        copy->prime_count = source->prime_count;
        for (i = 0; i < field_count; i++) {
            if ((error = key_fields_copy_trimmed((u8 *)copy_fields[i], (u8 *)source_fields[i], (u8 *)source_fields[0], (u8 **)source_fields, 1, pool)) != 0) break;
        }
        break;
    }
    lib_free(source_fields);
    lib_free(copy_fields);
    if (error != 0) return error;
    return entry_list_append(pool, rsa_private_key_id, copy);
}
