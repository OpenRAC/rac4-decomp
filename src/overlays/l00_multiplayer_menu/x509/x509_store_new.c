/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 cert_table;
    s32 lookups;
    s32 fC;
    s32 f10;
    s32 ex_data[2];
    s32 f1C;
    s32 f20;
} X509Store;
void *crypto_malloc(s32);
s32 lh_new(void *, void *);
s32 sk_new(s32);
void *libc_memset(void *, s32, s32);
void crypto_new_ex_data(s32, void *, void *);
extern s32 x509_store_ex_data_methods;
extern void x509_object_hash(void);
extern void x509_object_cmp(void);
/* Allocates a certificate store with its hash table, lookup method stack and extra data. Returns
   it, or 0 if memory runs out. */
X509Store *X509_STORE_new(void) {
    s32 certs;
    s32 lookups;
    s32 *ex_data;
    X509Store *store;
    store = crypto_malloc(0x24);
    if (store == 0) return 0;
    certs = lh_new((void *)x509_object_hash, (void *)x509_object_cmp);
    store->f0 = 1;
    store->cert_table = certs;
    ex_data = store->ex_data;
    lookups = sk_new(0);
    store->fC = 0;
    store->f10 = 0;
    store->lookups = lookups;
    libc_memset(ex_data, 0, 8);
    store->f1C = 1;
    crypto_new_ex_data(x509_store_ex_data_methods, store, ex_data);
    return store;
}
