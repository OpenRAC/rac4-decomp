/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004C39F8 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"




struct S_004C37E0;

struct S_004C39F8;

typedef struct {
    u8 b[32];
} B_004C37E0;

typedef struct S_004C37E0 S_004C37E0;

typedef struct {
    char _p0[0x4];
    s32 (*f4)(S_004C37E0 *);
} V_004C37E0;

typedef struct {
    char _p0[0x10];
    void *f10;
} K_004C37E0;

typedef struct {
    K_004C37E0 *f0;
    char _p4[0x8 - 0x4];
    u64 f8;
    char _p10[0x78 - 0x10];
    char f78[0xA0 - 0x78];
    char *fA0;
    char _pA4[0xA8 - 0xA4];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    B_004C37E0 fB8;
} A_004C37E0;

typedef struct {
    char _p0[0x114];
    s32 f114;
    s32 f118;
} D_004C37E0;

struct S_004C37E0 {
    char _p0[0x8];
    V_004C37E0 *f8;
    char _pC[0x24 - 0xC];
    s32 f24;
    char _p28[0x84 - 0x28];
    char *f84;
    s32 f88;
    s32 f8C;
    B_004C37E0 f90;
    char _pB0[0xB4 - 0xB0];
    s32 fB4;
    s32 fB8;
    s32 fBC;
    char _pC0[0xDC - 0xC0];
    D_004C37E0 *fDC;
    char _pE0[0xE8 - 0xE0];
    u64 fE8;
    char fF0[0xFC - 0xF0];
    s32 fFC;
    u64 f100;
    char _p108[0x110 - 0x108];
    s32 f110;
    s32 f114;
    char _p118[0x128 - 0x118];
    void *f128;
    char _p12C[0x130 - 0x12C];
};

extern s32 *func_L00_00507D60(void);

extern void crypto_free(void *);

extern s32 crypto_add_lock(void *, s32, s32, char *, s32);

extern void evp_md_ctx_free(void *);

extern void SSL_CTX_free(A_004C37E0 *);

typedef struct S_004C39F8 S_004C39F8;
typedef struct {
    char _p0[0xC];
    void (*free)(S_004C39F8 *);
} M_004C39F8;
struct S_004C39F8 {
    char _p0[0x8];
    M_004C39F8 *method;
    void *read_bio;
    void *write_bio;
    void *buffer_bio;
    char _p18[0x3C - 0x18];
    void *init_buffer;
    char _p40[0x60 - 0x40];
    void *cipher_list;
    void *sorted_cipher_list;
    char _p68[0x84 - 0x68];
    void *cert;
    void *f88;
    char _p8C[0xB0 - 0x8C];
    void *session;
    char _pB4[0xDC - 0xB4];
    void *ctx;
    char _pE0[0xF0 - 0xE0];
    char ex_data[0xF8 - 0xF0];
    void *client_ca_names;
    s32 references;
    char _p100[0x128 - 0x100];
    void *f128;
};

extern char str_ssl_lib_c[];
extern void crypto_free_ex_data(s32, void *, void *);
extern void *bio_pop(void *);
extern void bio_free(void *);
extern void bio_free_all(void *);
extern void buf_mem_free(void *);
extern void sk_free(void *);
extern void ssl_clear_bad_session(S_004C39F8 *);
extern void ssl_session_free(void *);
extern void ssl_clear_cipher_contexts(S_004C39F8 *);
extern void ssl_dispatch_cert_free(void *);
extern void x509_name_free_callback(void *);
extern void sk_pop_free(void *, void (*)(void *));
extern void ssl_cert_free(void *);

/* Drops a reference to the connection; when none is left, frees its BIOs, buffers, session,
   cipher contexts, certificate, context reference and method data, then the connection. */
void ssl_connection_free(S_004C39F8 *ssl) {
    s32 g;

    g = *func_L00_00507D60();
    if (crypto_add_lock(&ssl->references, -1, 0xF, str_ssl_lib_c, 0x160) > 0) {
        return;
    }
    crypto_free_ex_data(g, ssl, ssl->ex_data);
    if (ssl->buffer_bio != 0) {
        if (ssl->buffer_bio == ssl->write_bio) {
            ssl->write_bio = bio_pop(ssl->write_bio);
        }
        bio_free(ssl->buffer_bio);
        ssl->buffer_bio = 0;
    }
    if (ssl->read_bio != 0) {
        bio_free_all(ssl->read_bio);
    }
    if (ssl->write_bio != 0 && ssl->write_bio != ssl->read_bio) {
        bio_free_all(ssl->write_bio);
    }
    if (ssl->init_buffer != 0) {
        buf_mem_free(ssl->init_buffer);
    }
    if (ssl->cipher_list != 0) {
        sk_free(ssl->cipher_list);
    }
    if (ssl->sorted_cipher_list != 0) {
        sk_free(ssl->sorted_cipher_list);
    }
    if (ssl->session != 0) {
        ssl_clear_bad_session(ssl);
        ssl_session_free(ssl->session);
    }
    ssl_clear_cipher_contexts(ssl);
    if (ssl->f88 != 0) {
        sk_pop_free(ssl->f88, ssl_dispatch_cert_free);
    }
    if (ssl->cert != 0) {
        ssl_cert_free(ssl->cert);
    }
    if (ssl->f128 != 0) {
        evp_md_ctx_free(ssl->f128);
    }
    if (ssl->ctx != 0) {
        SSL_CTX_free(ssl->ctx);
    }
    if (ssl->client_ca_names != 0) {
        sk_pop_free(ssl->client_ca_names, x509_name_free_callback);
    }
    if (ssl->method != 0) {
        ssl->method->free(ssl);
    }
    crypto_free(ssl);
}
