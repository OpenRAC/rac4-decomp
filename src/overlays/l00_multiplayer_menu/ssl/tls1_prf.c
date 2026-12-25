/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004EF240 (src/levels/39_multiplayer_menu/L39_004ECE38.c, GPL-3.0), the same code in both games. */

extern s32 tls1_p_hash(s32, u8 *, s32, s32, s32, u8 *, s32);
/* The TLS 1.0 pseudorandom function: splits the secret in two halves, expands each with its own
   digest and XORs the two outputs. Returns 1 on success. */
s32 tls1_prf(s32 md5, s32 sha1, s32 seed, s32 seed_length, u8 *secret, s32 secret_length, u8 *out, u8 *scratch, s32 out_length) {
    s32 half = secret_length / 2;
    u8 *second_half = secret + half;
    s32 i;
    half += secret_length & 1;
    if (!tls1_p_hash(md5, secret, half, seed, seed_length, out, out_length)) {
        return 0;
    }
    if (!tls1_p_hash(sha1, second_half, half, seed, seed_length, scratch, out_length)) {
        return 0;
    }
    for (i = 0; i < out_length; i++) {
        out[i] ^= scratch[i];
    }
    return 1;
}
