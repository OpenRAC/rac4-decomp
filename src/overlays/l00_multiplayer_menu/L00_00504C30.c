/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004C8E30 (L39); names from relocations vs retail. */
#include "common.h"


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

struct S_004C8748;

typedef struct X_004C8748 {
    char _p0[0xDC];
    s32 (*client_cert_cb)(struct S_004C8748 *, void **, void **);
} X_004C8748;

typedef struct S_004C8748 {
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
} S_004C8748;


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

extern void func_L00_004F84C8(s32, s32, s32, s32, s32);

extern void func_L00_00505D50(SSL_004C8950 *, s32, s32);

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
typedef struct E_004C8E30 { s32 (*enc)(void *, s32); s32 (*mac)(void *, u8 *, s32); } E_004C8E30;
typedef struct M_004C8E30 { char pad[0x54]; E_004C8E30 *ssl3_enc; } M_004C8E30;
typedef struct R_004C8E30 { s32 type; u32 length; u32 off; u8 *data; u8 *input; } R_004C8E30;
typedef struct S3_004C8E30 { char pad[0x98]; u32 rbuf_len; char pad2[0x18]; R_004C8E30 rrec; } S3_004C8E30;
typedef struct S_004C8E30 {
    s32 version; char pad4[4]; M_004C8E30 *method; char pad0C[0x2C];
    s32 rstate; char pad3C[0xC]; u8 *packet; u32 packet_length; char pad50[4];
    S3_004C8E30 *s3; char pad58[0x10];
    u32 mac_size; s32 expand; s32 read_hash; char pad74[0x3C];
    void *session; char padB4[0x4C]; u64 options; s32 first_packet;
} S_004C8E30;
struct S_004C8C10;
extern s32 func_L00_00504A10(struct S_004C8C10 *, s32, s32, s32);
extern s32 func_L00_004FE0B0(void *, u32);
extern s32 func_0011A2DC(const void *, const void *, u32);

s32 func_L00_00504C30(S_004C8E30 *s) {
    R_004C8E30 *rr;
    void *sess;
    u8 *p;
    u8 md[0x20];
    s16 version;
    s32 n, i, ret = -1, al, clear = 0;
    u32 extra;
    u32 mac_size;
    s32 ssl_major, ssl_minor;

    rr = &s->s3->rrec;
    sess = s->session;
    if (s->options & 0x20) extra = 0x4000; else extra = 0;
again:
    if (s->rstate != 0xF1 || s->packet_length < 5) {
        n = func_L00_00504A10((struct S_004C8C10 *)s, 5, 0x4805, 0);
        if (n <= 0) return n;
        s->rstate = 0xF1;
        p = s->packet;
        rr->type = *(p++);
        ssl_major = *(p++);
        ssl_minor = *(p++);
        version = (ssl_major << 8) | ssl_minor;
        rr->length = (p[0] << 8) | p[1];
        if (s->first_packet) {
            s->first_packet = 0;
        } else if (version != s->version) {
            func_L00_004F84C8(0x14, 0x8F, 0x10B, 0, 0);
            s->version = version;
            al = 0x46;
            goto f_err;
        }
        if ((version >> 8) != 3) {
            func_L00_004F84C8(0x14, 0x8F, 0x10B, 0, 0);
            goto err;
        }
        if (rr->length > 0x4800 + extra) {
            al = 0x16;
            func_L00_004F84C8(0x14, 0x8F, 0xC6, 0, 0);
            goto f_err;
        }
        if (rr->length > s->s3->rbuf_len - 5) {
            if (!func_L00_004FE0B0(s, rr->length + 5)) {
                func_L00_004F84C8(0x14, 0x8F, 0x21, 0, 0);
                al = 0x50;
                goto f_err;
            }
        }
        s->rstate = 0xF1;
    }
    if (s->rstate == 0xF1) {
        if (rr->length > s->packet_length - 5) {
            i = rr->length;
            n = func_L00_00504A10((struct S_004C8C10 *)s, i, i, 1);
            if (n <= 0) return n;
        }
        s->rstate = 0xF0;
    }
    rr->input = s->packet + 5;
    s->rstate = 0xF0;
    if (rr->length > 0x4800 + extra) {
        al = 0x16;
        func_L00_004F84C8(0x14, 0x8F, 0x96, 0, 0);
        goto f_err;
    }
    rr->data = rr->input;
    if (!s->method->ssl3_enc->enc(s, 0)) {
        al = 0x33;
        goto f_err;
    }
    if (sess == 0 || s->read_hash == 0 || s->expand == 0) clear = 1;
    if (!clear) {
        mac_size = s->mac_size;
        if (rr->length > 0x4400 + extra + mac_size) {
            al = 0x16;
            func_L00_004F84C8(0x14, 0x8F, 0xCD, 0, 0);
            goto f_err;
        }
        if (rr->length < mac_size) {
            al = 0x32;
            func_L00_004F84C8(0x14, 0x8F, 0xA0, 0, 0);
            goto f_err;
        }
        rr->length -= mac_size;
        i = s->method->ssl3_enc->mac(s, md, 0);
        if (func_0011A2DC(md, rr->data + rr->length, mac_size) != 0) {
            al = 0x14;
            func_L00_004F84C8(0x14, 0x8F, 0x71, 0, 0);
            ret = -1;
            goto f_err;
        }
    }
    if (rr->length > 0x4000 + extra) {
        al = 0x16;
        func_L00_004F84C8(0x14, 0x8F, 0x92, 0, 0);
        goto f_err;
    }
    rr->off = 0;
    s->packet_length = 0;
    if (rr->length == 0) goto again;
    return 1;
f_err:
    func_L00_00505D50((void *)s, 2, al);
err:
    return ret;
}
