/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern char D_L00_004ACE68[];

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
    s32 fA8;
    char _pAC[0xB8 - 0xAC];
    void *ciphers;
    char ex_data[0xD0 - 0xBC];
} S;

extern s32 D_L00_00499D04[];
extern s32 func_L00_004FAAF0(void *, s32, s32, char *, s32);
extern void crypto_free_ex_data(s32, void *, void *);
extern void libc_memset(void *, s32, s32);
extern void func_L00_00520F68(s32);
extern void ssl_cert_free(void *);
extern void ssl_dispatch_cert_free(void *);
extern void sk_free(void *);
extern void crypto_free(void *);

/* Drops one reference to an SSL session and frees it with its certificates when none is left. */
void func_L00_00507938(void *arg0) {
    S *ss = arg0;
    s32 i;

    i = func_L00_004FAAF0(&ss->references, -1, 0xE, D_L00_004ACE68, 0x172);
    if (i > 0) {
        return;
    }
    crypto_free_ex_data(D_L00_00499D04[0], ss, ss->ex_data);
    libc_memset(ss->key_arg, 0, sizeof(ss->key_arg));
    libc_memset(ss->master_key, 0, sizeof(ss->master_key));
    libc_memset(ss->session_id, 0, sizeof(ss->session_id));
    if (ss->fA8 != 0) {
        func_L00_00520F68(ss->fA8);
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
    libc_memset(ss, 0, sizeof(S));
    crypto_free(ss);
}
