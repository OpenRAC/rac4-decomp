/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D2AF8 (src/levels/39_multiplayer_menu/L39_004D2AF8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 dnas_read_challenge_data(s32, u8 *, u8 *, u8 *);
extern s32 dnas_digest_report(u8 *, u8 *);
extern s32 dnas_triple_cbc_decrypt_three_keys(s32, s32, s32, s32, s32, s32, s32);
extern s32 dnas_read_protected_record(u8 *, u8 *, u8 *, u32 *);
extern s32 crypto_process_buffer_128_mp_menu(u8 *, s32, u8 *, u32, u8 *, s32, u32 *);
extern s32 dnas_random_menu(void);

/* Reads the challenge data, derives keys from the report, signs the input digest with a
   public-key step and writes the response and its tag. Returns 0, or -1. */
s32 dnas_build_challenge_reply(u8 *input, u8 *report, u8 *challenge, u8 *response, u8 *tag) {
    u8 nonce[16];
    u8 encrypted[128];
    u8 plain[1024];
    u8 key[32];
    u8 key2[32];
    u32 len;
    u32 len2;
    s32 ret = -1;
    u32 i;
    u32 j;
    u32 k;
    u8 *public_key;
    u8 *wrapped_key;

    DNAS_BEGIN(func_L00_0050E8F8, 0, func_L00_005336A0);
    public_key = challenge + 0x20;
    wrapped_key = challenge + 0xA0;
    if (dnas_read_challenge_data(0x10000, input, challenge, nonce) < 0) {
        ret = -1;
        goto wipe;
    }
    if (dnas_digest_report(report, key) < 0) {
        ret = -1;
        goto wipe;
    }
    if (dnas_triple_cbc_decrypt_three_keys((s32)wrapped_key, (s32)key, (s32)(key + 8), (s32)(key + 16), (s32)key2, (s32)(key + 24), 4) < 0) {
        ret = -1;
        goto wipe;
    }
    if (dnas_read_protected_record(input, key2, plain, &len) < 0) {
        ret = -1;
        goto wipe;
    }
    if (crypto_process_buffer_128_mp_menu(public_key, 0x80, plain, len, encrypted, 0x80, &len2) < 0) {
        ret = -1;
        goto wipe;
    }
    for (k = 0; k < 0x90; k++) {
        response[k] = 0;
    }
    {
        u8 *s = nonce;
        for (j = 0; j < 16; j++) {
            response[j] = s[j];
        }
    }
    {
        u8 *d = response + 16;
        u8 *s = encrypted;
        for (j = 0; j < len2; j++) {
            d[j] = s[j];
        }
    }
    {
        u8 *s = nonce;
        for (j = 0; j < 16; j++) {
            tag[j] = s[j];
        }
    }
    ret = 0;
wipe:
    {
        u8 *q = nonce;
        for (i = 0; i < 16; i++) {
            q[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = encrypted;
        for (i = 0; i < 128; i++) {
            q[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = plain;
        for (i = 0; i < 1024; i++) {
            q[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = key;
        for (i = 0; i < 32; i++) {
            q[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = key2;
        for (i = 0; i < 32; i++) {
            q[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L00_0050E8F8, 0, func_L00_005336A0);
    return ret;
}
