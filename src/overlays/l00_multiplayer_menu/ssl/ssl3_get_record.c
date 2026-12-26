/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004C8E30 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"


typedef struct K_004C8748 {
    void *x509;
    void *privatekey;
} K_004C8748;

typedef struct C_004C8748 {
    s32 f0;
    K_004C8748 *key;
} C_004C8748;

typedef struct S3_004C8748 {
    char _p0[0x16C];
    s32 cert_req;
} S3_004C8748;

struct SslConnection;

typedef struct X_004C8748 {
    char _p0[0xDC];
    s32 (*client_cert_cb)(struct SslConnection *, void **, void **);
} X_004C8748;

typedef struct SslConnection {
    s32 version;
    char _p4[0x18 - 0x4];
    s32 rwstate;
    char _p1C[0x30 - 0x1C];
    s32 state;
    char _p34[0x40 - 0x34];
    s32 init_num;
    s32 init_off;
    char _p48[0x54 - 0x48];
    S3_004C8748 *s3;
    char _p58[0x84 - 0x58];
    C_004C8748 *cert;
    char _p88[0xDC - 0x88];
    X_004C8748 *ctx;
} SslConnection;


typedef struct {
    void *x509;
    void *privatekey;
} PK_004C8950;

typedef struct {
    s32 peer_cert_type;
    u8 pad4[0x1C];
    void *rsa_a;
    void *rsa_b;
    void *rsa_c;
    void *dh_a;
    void *dh_b;
    u8 pad34[0xC];
    PK_004C8950 peer_pkeys[1];
} SC_004C8950;

typedef struct {
    u8 pad0[0x90];
    SC_004C8950 *sess_cert;
} SESS_004C8950;

typedef struct {
    u8 pad0[0x10];
    long algorithms;
    long algo_strength;
} CIPH_004C8950;

typedef struct {
    u8 pad0[0x15C];
    CIPH_004C8950 *new_cipher;
} S3_004C8950;

typedef struct {
    u8 pad0[0x54];
    S3_004C8950 *s3;
    u8 pad58[0x58];
    SESS_004C8950 *session;
} SSL_004C8950;

extern void ERR_put_error(s32, s32, s32, s32, s32);

extern void ssl3_send_alert(SSL_004C8950 *, s32, s32);

typedef struct S3_004C8C10 {
    char pad[0x8C];
    s32 left;
    s32 offset;
    u8 *buf;
    s32 len;
} S3_004C8C10;

typedef struct S_004C8C10 {
    char pad0[0xC];
    void *rbio;
    char pad10[8];
    s32 rwstate;
    char pad1C[0x2C];
    u8 *packet;
    u32 packet_length;
    char pad50[4];
    S3_004C8C10 *s3;
    s32 read_ahead;
} S_004C8C10;

/* OpenSSL ssl3_get_record (s3_pkt.c), 0.9.6 layout */
typedef struct SslEncryptionMethod { s32 (*enc)(void *, s32); s32 (*mac)(void *, u8 *, s32); } SslEncryptionMethod;
typedef struct SslMethod { char pad[0x54]; SslEncryptionMethod *ssl3_enc; } SslMethod;
typedef struct SslRecord { s32 type; u32 length; u32 off; u8 *data; u8 *input; } SslRecord;
typedef struct Ssl3State { char pad[0x98]; u32 rbuf_len; char pad2[0x18]; SslRecord rrec; } Ssl3State;
typedef struct S_004C8E30 {
    s32 version; char pad4[4]; SslMethod *method; char pad0C[0x2C];
    s32 rstate; char pad3C[0xC]; u8 *packet; u32 packet_length; char pad50[4];
    Ssl3State *s3; char pad58[0x10];
    u32 mac_size; s32 expand; s32 read_hash; char pad74[0x3C];
    void *session; char padB4[0x4C]; u64 options; s32 first_packet;
} S_004C8E30;
struct S_004C8C10;
extern s32 ssl3_read_n(struct S_004C8C10 *, s32, s32, s32);
extern s32 ssl3_grow_read_buffer(void *, u32);
extern s32 libc_memcmp(const void *, const void *, u32);

/* Reads one SSL 3 record, checks its version and length, decrypts it and verifies the MAC,
   skipping empty records. Returns 1, or a failure result after any alert. */
s32 ssl3_get_record(S_004C8E30 *ssl) {
    SslRecord *record;
    void *session;
    u8 *p;
    u8 computed_mac[0x20];
    s16 version;
    s32 n, i, ret = -1, alert, is_clear = 0;
    u32 extra_len;
    u32 mac_size;
    s32 ssl_major, ssl_minor;

    record = &ssl->s3->rrec;
    session = ssl->session;
    if (ssl->options & 0x20) extra_len = 0x4000; else extra_len = 0;
again:
    if (ssl->rstate != 0xF1 || ssl->packet_length < 5) {
        n = ssl3_read_n((struct S_004C8C10 *)ssl, 5, 0x4805, 0);
        if (n <= 0) return n;
        ssl->rstate = 0xF1;
        p = ssl->packet;
        record->type = *(p++);
        ssl_major = *(p++);
        ssl_minor = *(p++);
        version = (ssl_major << 8) | ssl_minor;
        record->length = (p[0] << 8) | p[1];
        if (ssl->first_packet) {
            ssl->first_packet = 0;
        } else if (version != ssl->version) {
            ERR_put_error(0x14, 0x8F, 0x10B, 0, 0);
            ssl->version = version;
            alert = 0x46;
            goto f_err;
        }
        if ((version >> 8) != 3) {
            ERR_put_error(0x14, 0x8F, 0x10B, 0, 0);
            goto err;
        }
        if (record->length > 0x4800 + extra_len) {
            alert = 0x16;
            ERR_put_error(0x14, 0x8F, 0xC6, 0, 0);
            goto f_err;
        }
        if (record->length > ssl->s3->rbuf_len - 5) {
            if (!ssl3_grow_read_buffer(ssl, record->length + 5)) {
                ERR_put_error(0x14, 0x8F, 0x21, 0, 0);
                alert = 0x50;
                goto f_err;
            }
        }
        ssl->rstate = 0xF1;
    }
    if (ssl->rstate == 0xF1) {
        if (record->length > ssl->packet_length - 5) {
            i = record->length;
            n = ssl3_read_n((struct S_004C8C10 *)ssl, i, i, 1);
            if (n <= 0) return n;
        }
        ssl->rstate = 0xF0;
    }
    record->input = ssl->packet + 5;
    ssl->rstate = 0xF0;
    if (record->length > 0x4800 + extra_len) {
        alert = 0x16;
        ERR_put_error(0x14, 0x8F, 0x96, 0, 0);
        goto f_err;
    }
    record->data = record->input;
    if (!ssl->method->ssl3_enc->enc(ssl, 0)) {
        alert = 0x33;
        goto f_err;
    }
    if (session == 0 || ssl->read_hash == 0 || ssl->expand == 0) is_clear = 1;
    if (!is_clear) {
        mac_size = ssl->mac_size;
        if (record->length > 0x4400 + extra_len + mac_size) {
            alert = 0x16;
            ERR_put_error(0x14, 0x8F, 0xCD, 0, 0);
            goto f_err;
        }
        if (record->length < mac_size) {
            alert = 0x32;
            ERR_put_error(0x14, 0x8F, 0xA0, 0, 0);
            goto f_err;
        }
        record->length -= mac_size;
        i = ssl->method->ssl3_enc->mac(ssl, computed_mac, 0);
        if (libc_memcmp(computed_mac, record->data + record->length, mac_size) != 0) {
            alert = 0x14;
            ERR_put_error(0x14, 0x8F, 0x71, 0, 0);
            ret = -1;
            goto f_err;
        }
    }
    if (record->length > 0x4000 + extra_len) {
        alert = 0x16;
        ERR_put_error(0x14, 0x8F, 0x92, 0, 0);
        goto f_err;
    }
    record->off = 0;
    ssl->packet_length = 0;
    if (record->length == 0) goto again;
    return 1;
f_err:
    ssl3_send_alert((void *)ssl, 2, alert);
err:
    return ret;
}
