/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { u8 b[13]; } Type13;
typedef struct { u8 b[32]; } Type32;
typedef struct { Type13 a; Type32 b; Type32 c; u8 pad[19]; } Type77;
typedef struct { char pad[0x10]; s32 master_key_length; u8 master_key[1]; } Type5;
typedef struct { char pad[0x104]; s32 md5_digest; s32 sha1_digest; } Type4;
typedef struct { char pad[0x44]; Type32 f44; Type32 f64; } Type6;
typedef struct { char pad[0x54]; Type6 *s3; char pad2[0x58]; Type5 *session; char pad3[0x28]; Type4 *ctx; } Type1;
extern Type13 tls_label_key_expansion[];
extern s32 tls1_prf(s32 a0, s32 a1, s32 a2, s32 a3, u8 *a4, s32 a5, u8 *a6, u8 *a7, s32 a8);

/* Derives the TLS key block from the master secret, the label and both random values. */
s32 tls1_generate_key_block(Type1 *ssl, u8 *out, u8 *scratch, s32 out_length) {
    Type77 buf;
    Type5 *session;
    Type4 *ssl_ctx;
    s32 r;

    buf.a = tls_label_key_expansion[0];
    buf.b = ssl->s3->f44;
    buf.c = ssl->s3->f64;
    session = ssl->session;
    ssl_ctx = ssl->ctx;
    r = tls1_prf(ssl_ctx->md5_digest, ssl_ctx->sha1_digest, (s32)&buf, 0x4D, session->master_key, session->master_key_length, out, scratch, out_length);
    return r;
}
