/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 cache;
    void *certs;
    void *get_cert_methods;
    void *verify;
    void *verify_cb;
    struct { void *sk; s32 dummy; } ex_data;
    s32 references;
    s32 depth;
} STORE_004F19E8;
extern void *x509_store_ex_data_methods __attribute__((section(".data")));
extern void crypto_free(void *);
extern void func_L00_0052D890(s32 *);
extern void X509_LOOKUP_init(void *);
extern void X509_LOOKUP_free(void *);
extern void sk_free(void *);
extern void crypto_free_ex_data(void *, void *, void *);
extern void lh_doall(void *, void *);
extern void func_L00_004F89B0(void *);

/* Releases a certificate store: its lookup methods, extra data and certificates. */
void func_L00_0052D8D0(STORE_004F19E8 *store) {
    s32 *methods;
    s32 i;

    methods = store->get_cert_methods;
    for (i = 0; i < methods[0]; i++) {
        void *lookup = ((void **)methods[1])[i];
        X509_LOOKUP_init(lookup);
        X509_LOOKUP_free(lookup);
    }
    sk_free(methods);
    crypto_free_ex_data(x509_store_ex_data_methods, store, &store->ex_data);
    lh_doall(store->certs, func_L00_0052D890);
    func_L00_004F89B0(store->certs);
    crypto_free(store);
}
