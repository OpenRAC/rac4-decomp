/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D4730 (src/levels/39_multiplayer_menu/L39_004D4700.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 dnas_triple_cbc_encrypt(s32, s32, s32, s32, s32, s32, s32);
extern s32 dnas_encode_record_block(s32 output, s32 input, s32 material);
extern s32 dnas_random_menu(void);
extern s32 dnas_des_encrypt(s32, s32, s32, s32);
extern s32 dnas_triple_cbc_encrypt_two_key(s32, s32, s32, s32, s32, s32);
extern u8 D_0049E840[];
extern u8 D_0049E860[];

/* Copy n bytes from the source to the destination. */
static __inline__ void copy(u8 *dst, u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* Frame input_length input bytes and the identifier with the supplied key material and
 * type. Set outlen and return zero if the record fits and encodes in out, otherwise -1. */
s32 dnas_pack_record(u8 *out, u32 capacity, u32 *out_length, u8 *input, u32 input_length, s32 key, s32 identifier, s32 material, s32 wrapping_key, u8 type)
{
    u8 scratch[capacity];
    u8 k1[32];
    u8 k2[32];
    s32 status;
    u32 padded_length;
    u8 *p;
    u8 *q;
    u8 *d;
    u8 *e;
    u8 *k2p;
    s32 i;
    u32 j;
    s32 k;
    u32 l;

    status = -1;
    DNAS_BEGIN(func_L00_00510530, 0, func_L00_005336A0);
    padded_length = (input_length + 7) / 8 * 8;
    *out_length = padded_length + 0x18;
    if (capacity < padded_length + 0x18) {
        *out_length = 0;
        goto wipe;
    }
    p = scratch;
    q = scratch;
    for (i = 0; i < 8; i++) {
        q[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
    p[0] = p[0] * 4 + type;
    p += 8;
    for (i = 0; i < 8; i++) {
        p[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
    p += 8;
    if (dnas_encode_record_block((s32)p, identifier, material) < 0) {
        status = -1;
        goto wipe;
    }
    d = p + 8;
    for (l = 0; l < input_length; l++) {
        d[l] = input[l];
    }
    if (dnas_des_encrypt(key, wrapping_key, (s32)k1, 4) < 0) {
        status = -1;
        goto wipe;
    }
    e = scratch + 8;
    if (dnas_triple_cbc_encrypt((s32)e, (s32)(k1 + 0x18), (s32)(k1 + 8), (s32)(k1 + 0x10), (s32)e, (s32)k1, (*out_length - 8) / 8) < 0) {
        status = -1;
        goto wipe;
    }
    for (k = 0; k < 8; k++) {
        out[k] = scratch[k];
    }
    p = out + 8;
    copy(p, scratch + 16, padded_length + 8);
    d = out + padded_length + 16;
    for (k = 0; k < 8; k++) {
        d[k] = e[k];
    }
    if (dnas_triple_cbc_encrypt_two_key((s32)(out + 0x18), (s32)out, (s32)(out + 0x10), (s32)(out + 0x18), (s32)p, (*out_length - 0x18) / 8) < 0) {
        status = -1;
        goto wipe;
    }
    k2p = k2;
    status = -1;
    if (dnas_des_encrypt((s32)D_0049E840, (s32)D_0049E860, (s32)k2p, 4) < 0) {
        goto wipe;
    }
    if (dnas_triple_cbc_encrypt((s32)p, (s32)k2p, (s32)(k2p + 0x10), (s32)(k2p + 8), (s32)p, (s32)(k2p + 0x18), (*out_length - 8) / 8) >= 0) {
        status = 0;
    }
wipe:
    for (j = 0; j < capacity; j++) {
        scratch[j] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
    q = k1;
    for (i = 0; i < 32; i++) {
        q[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
    k2p = k2;
    for (j = 0; j < 32; j++) {
        k2p[j] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
    DNAS_END(func_L00_00510530, 0, func_L00_005336A0);
    return status;
}
