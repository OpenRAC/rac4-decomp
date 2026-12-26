/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern char str_ssl_sess_c_l00[];

typedef struct {
    char _p0[0x8];
    char key_arg[0x8];
    char _p10[0x14 - 0x10];
    char master_key[0x30];
    char _p44[0x48 - 0x44];
    char session_id[0x20];
    char _p68[0x90 - 0x68];
    void *sess_cert;
    void *peer;
    s32 references;
    char _p9C[0xA8 - 0x9C];
    s32 time;
    char _pAC[0xB8 - 0xAC];
    void *ciphers;
    char ex_data[0xD0 - 0xBC];
} SslSessionView;

extern s32 ssl_session_ex_data_class_l00[];
extern s32 crypto_add_lock(void *, s32, s32, char *, s32);
extern void crypto_free_ex_data(s32, void *, void *);
extern void libc_memset(void *, s32, s32);
extern void crypto_free_level(s32);
extern void ssl_cert_free(void *);
extern void ssl_dispatch_cert_free(void *);
extern void sk_free(void *);
extern void crypto_free(void *);

/* Drops one reference to an SSL session and frees it with its certificates when none is left. */
void ssl_session_free(void *arg0) {
    SslSessionView *ss = arg0;
    s32 i;

    i = crypto_add_lock(&ss->references, -1, 0xE, str_ssl_sess_c_l00, 0x172);
    if (i > 0) {
        return;
    }
    crypto_free_ex_data(ssl_session_ex_data_class_l00[0], ss, ss->ex_data);
    libc_memset(ss->key_arg, 0, sizeof(ss->key_arg));
    libc_memset(ss->master_key, 0, sizeof(ss->master_key));
    libc_memset(ss->session_id, 0, sizeof(ss->session_id));
    if (ss->time != 0) {
        crypto_free_level(ss->time);
    }
    if (ss->sess_cert != 0) {
        ssl_cert_free(ss->sess_cert);
    }
    if (ss->peer != 0) {
        ssl_dispatch_cert_free(ss->peer);
    }
    if (ss->ciphers != 0) {
        sk_free(ss->ciphers);
    }
    libc_memset(ss, 0, sizeof(SslSessionView));
    crypto_free(ss);
}
