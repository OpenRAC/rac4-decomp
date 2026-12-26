/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "dnas.h"
#include "names/game.h"
#include "names/game_data.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_chain_b(s32, s32, s32, u32);

/* one step's two operands of `dnas_run_cipher_chain` */
typedef struct {
    u8 first[8];
    u8 second[8];
} StepPair;

extern s32 dnas_service_started;
extern u8 dnas_device_key_sealed_data[32];
extern u8 dnas_device_key_iv[8];
extern u8 dnas_device_key_unseal_key[8];
extern s32 dnas_decrypt_with_library_key(u8 *, u8 *, s32);
extern s32 dnas_get_device_identity(u8 *);
extern s32 dnas_run_cipher_chain(StepPair *, u8 *, u8 *, u8 *, u8 *, u8 *);
extern s32 dnas_des_cbc_encrypt(void *, void *, void *, void *, s32);
extern void dnas_sha1(void *, s32, u8 *);
extern s32 dnas_random(void);

/* Copy n bytes from the source to the destination. */
static __inline__ void copy(u8 *dst, u8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill(u8 *dst, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* Derive the 32-byte device key at out from the device record and the library's sealed keys. Return
 * zero, -8 when the service is not running or -0x191. */
s32 dnas_derive_device_key(u8 *out) {
    u8 sealed[32];
    u8 iv[8];
    u8 id[8];
    u8 key[8];
    u8 record[168];
    u8 pairs[128];
    u8 device[16];
    u8 hash[20];
    u8 keys[32];
    s32 ret;

    __builtin_memcpy(sealed, dnas_device_key_sealed_data, 32);
    __builtin_memcpy(iv, dnas_device_key_iv, 8);
    __builtin_memcpy(key, dnas_device_key_unseal_key, 8);
    DNAS_BEGIN(func_003F4520, 0, func_00404B10);
    if (dnas_service_started != 1) {
        ret = -8;
        goto cleanup;
    }
    if (dnas_des_cbc_encrypt(sealed, key, keys, iv, 4) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (dnas_decrypt_with_library_key(key, id, 1) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (dnas_get_device_identity(device) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    copy(record, device, 16);
    copy(record + 16, device + 12, 4);
    copy(record + 20, device + 8, 4);
    copy(record + 24, device + 4, 4);
    copy(record + 28, device, 4);
    copy(record + 32, record, 32);
    copy(record + 64, record, 32);
    copy(record + 96, record, 32);
    copy(record + 128, record, 32);
    copy(record + 160, record, 8);
    if (dnas_des_cbc_encrypt(record, keys + 16, pairs, keys + 24, 16) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    dnas_sha1(record, 168, hash);
    if (dnas_run_cipher_chain((StepPair *)pairs, record, keys, keys + 8, id, hash) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    copy(out, record + 136, 32);
    ret = 0;
cleanup:
    randfill(record, 168);
    randfill(keys, 32);
    randfill(pairs, 128);
    randfill(device, 16);
    randfill(id, 8);
    randfill(hash, 20);
    DNAS_END(func_003F4520, 0, func_00404B10);
    return ret;
}
