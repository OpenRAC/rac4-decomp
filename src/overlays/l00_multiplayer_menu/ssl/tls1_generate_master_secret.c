/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 tls1_prf(s32 a0, s32 a1, s32 a2, s32 a3, u8 *a4, s32 a5, u8 *a6, u8 *a7, s32 a8);
extern s64 tls_label_master_secret[];

typedef struct SslRandom {
    u8 b[32];
} SslRandom;

/* Derives the 48-byte TLS master secret from the premaster secret and both random values.
   Returns 48, or 0 on failure. */
s32 tls1_generate_master_secret(u8 *ssl, s32 a1, s32 premaster, s32 premaster_length) {
    s64 seed[0xA];
    u8 scratch[0x30];
    u8 *pv;
    u8 *rv;
    s32 s0;

    __builtin_memcpy(seed, tls_label_master_secret, 13);
    pv = *(u8 **)(ssl + 0x54);
    *(SslRandom *)((u8 *)seed + 0xD) = *(SslRandom *)(pv + 0x64);
    *(SslRandom *)((u8 *)seed + 0x2D) = *(SslRandom *)(pv + 0x44);
    rv = *(u8 **)(ssl + 0xDC);
    s0 = 0x30;
    if (tls1_prf(*(s32 *)(rv + 0x104), *(s32 *)(rv + 0x108), (s32)seed, 0x4D,
                           premaster, premaster_length, *(u8 **)(ssl + 0xB0) + 0x14, scratch, s0) == 0) {
        s0 = 0;
    }
    return s0;
}
