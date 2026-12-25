/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14[2];
    s32 f1C;
    s32 f20;
} Type1;
void *crypto_malloc(s32);
s32 func_L00_004F8888(void *, void *);
s32 sk_new(s32);
void *libc_memset(void *, s32, s32);
void crypto_new_ex_data(s32, void *, void *);
extern s32 x509_store_ex_data_methods;
extern void x509_object_hash(void);
extern void x509_object_cmp(void);
/* Allocates a certificate store with its hash table, lookup method stack and extra data. Returns
   it, or 0 if memory runs out. */
Type1 *X509_STORE_new(void) {
    s32 certs;
    s32 lookups;
    s32 *ex_data;
    Type1 *store;
    store = crypto_malloc(0x24);
    if (store == 0) return 0;
    certs = func_L00_004F8888((void *)x509_object_hash, (void *)x509_object_cmp);
    store->f0 = 1;
    store->f4 = certs;
    ex_data = store->f14;
    lookups = sk_new(0);
    store->fC = 0;
    store->f10 = 0;
    store->f8 = lookups;
    libc_memset(ex_data, 0, 8);
    store->f1C = 1;
    crypto_new_ex_data(x509_store_ex_data_methods, store, ex_data);
    return store;
}
