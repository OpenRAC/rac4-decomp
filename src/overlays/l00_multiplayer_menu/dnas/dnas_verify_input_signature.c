/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D3B58 (src/levels/39_multiplayer_menu/L39_004D2AF8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 dnas_des_decrypt_menu(u8 *, u8 *, u8 *, s32);
extern void dnas_sha1_mp_menu(u8 *, s32, u8 *);
extern s32 crypto_process_buffer_128_mp_menu(u8 *, s32, u8 *, u32, u8 *, s32, u32 *);
extern s32 dnas_compare_bytes_protected(u8 *, u8 *, u32);
extern s32 dnas_random_menu(void);
extern u8 dnas_signature_key_decrypt_key[];
extern u8 dnas_signature_encrypted_public_key[];

/* Decrypts the built-in public key, hashes the first 0xFCC0 input bytes and compares that hash
   with the one recovered from the signature that follows. Returns 1 on match, 0 on mismatch, -1
   on error. */
s32 dnas_verify_input_signature(u8 *input) {
    u8 hash[0x14];
    u8 sig[0x80];
    u8 key[0xA2];
    u32 len;
    s32 status;
    u8 *public_key;
    u8 *recovered;
    u8 *digest;

    DNAS_BEGIN(func_L00_0050F958, 0, func_L00_005336A0);
    public_key = key;
    digest = hash;
    {
        u8 *src = dnas_signature_encrypted_public_key;
        u32 i;
        for (i = 0; i < 0xA2; i++) {
            public_key[i] = src[i];
        }
    }
    if (dnas_des_decrypt_menu(public_key, dnas_signature_key_decrypt_key, public_key, 6) < 0) {
        status = -1;
        recovered = sig;
        goto wipe;
    }
    dnas_sha1_mp_menu(input, 0xFCC0, digest);
    status = -1;
    recovered = sig;
    if (crypto_process_buffer_128_mp_menu(input + 0xFCC0, 0x80, public_key, 0xA2, recovered, 0x80, &len) < 0) {
        goto wipe;
    }
    if (len == 0x14) {
        status = dnas_compare_bytes_protected(hash, recovered, 0x14) == 0;
    }
wipe:
    {
        u8 *q = hash;
        s32 j;
        for (j = 0; j < 0x14; j++) {
            q[j] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    {
        s32 j;
        for (j = 0; j < 0x80; j++) {
            recovered[j] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    {
        u32 j;
        for (j = 0; j < 0xA2; j++) {
            public_key[j] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L00_0050F958, 0, func_L00_005336A0);
    return status;
}
