/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004C8568 (src/levels/39_multiplayer_menu/L39_004C8568.c, GPL-3.0), the same code in both games. */

typedef struct SslEncryptionMethod { char pad[0x1C]; s32 (*fn)(void *, s32, u8 *); } SslEncryptionMethod;
typedef struct T_004C8568 { char pad[0x54]; SslEncryptionMethod *m; } T_004C8568;
typedef struct EvpPkey { s32 type; s32 f4; char pad[4]; s32 fC; } EvpPkey;
typedef struct SslConnection {
    char pad0[8]; T_004C8568 *meth;
    char pad1[0x24]; s32 state;
    char pad2[8]; struct { s32 f0; u8 *data; } *buf;
    s32 f40; s32 f44;
    char pad3[0xC]; char *s3;
    char pad4[0x2C]; struct { s32 f0; struct { s32 f0; EvpPkey *key; } *p; } *cert;
} SslConnection;
extern s32 rsa_private_encrypt(s32, u8 *, u8 *, s32 *, s32);
extern s32 dsa_method_sign(s32, u8 *, s32, u8 *, s32 *, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 ssl3_do_write(SslConnection *, s32);
/* Builds the CertificateVerify message by signing the handshake digests with the client's RSA or
   DSA private key, then writes it. Returns -1 on failure. */
s32 ssl3_send_cert_verify(SslConnection *ssl) {
    u8 digests[0x30];
    s32 signature_len;
    u8 *body;
    u8 *message;
    EvpPkey *private_key;
    s32 rsa_len;
    u64 body_len;
    if (ssl->state == 0x1190) {
        message = ssl->buf->data;
        body = message + 4;
        private_key = ssl->cert->p->key;
        if (ssl->meth->m->fn(ssl, *(s32 *)(ssl->s3 + 0xFC), &digests[0x10]) == 0) goto err;
        if (private_key->type == 6) {
            if (ssl->meth->m->fn(ssl, *(s32 *)(ssl->s3 + 0xF8), digests) == 0) goto err;
            rsa_len = rsa_private_encrypt(0x24, digests, message + 6, (s32 *)private_key->fC, 1);
            if (rsa_len <= 0) {
                ERR_put_error(0x14, 0x9A, 0x804, 0, 0);
                goto err;
            }
            message[4] = rsa_len >> 8;
            body[1] = rsa_len;
            body_len = rsa_len + 2;
        } else if (private_key->type == 0x74) {
            if (!dsa_method_sign(private_key->f4, &digests[0x10], 0x14, message + 6, &signature_len, private_key->fC)) {
                ERR_put_error(0x14, 0x9A, 0x80A, 0, 0);
                goto err;
            }
            message[4] = signature_len >> 8;
            body[1] = signature_len;
            body_len = signature_len + 2;
        } else {
            ERR_put_error(0x14, 0x9A, 0x9D, 0, 0);
            goto err;
        }
        *message++ = 0xF;
        message[0] = (u8)((body_len >> 16) & 0xFF);
        message[1] = (u8)((body_len >> 8) & 0xFF);
        message[2] = (u8)(body_len & 0xFF);
        ssl->f40 = (s32)body_len + 4;
        ssl->f44 = 0;
    }
    return ssl3_do_write(ssl, 0x16);
err:
    return -1;
}
