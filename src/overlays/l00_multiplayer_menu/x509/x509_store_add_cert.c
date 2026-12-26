/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_004FAD28(s32);
extern void func_00541DB8(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *lh_insert(s32, void *);
extern void lh_delete(s32, void *);
extern s32 crypto_lock(s32, s32, void *, s32);
extern void *crypto_malloc(s32);
extern void x509_object_up_ref(void *);
extern char x509_store_source_path[];

typedef struct X509Object { s32 object_type; s32 certificate; } X509Object;
typedef struct X509Store { u8 pad[4]; s32 cert_table; } X509Store;

/* Adds a certificate to the store under a lock, taking a reference. If an equal entry already
   exists it restores it, records an error and returns 0; returns 1 on success. */
s32 X509_STORE_add_cert(X509Store *store, s32 cert) {
    s32 ret = 1;
    X509Object *object;
    void *previous;
    if (cert == 0) return 0;
    object = crypto_malloc(8);
    if (object == 0) {
        ERR_put_error(0xB, 0xE8, 0x21, 0, 0);
        return 0;
    }
    object->certificate = cert;
    object->object_type = 1;
    crypto_lock(9, 0xB, x509_store_source_path, 0x48);
    x509_object_up_ref(object);
    previous = lh_insert(store->cert_table, object);
    if (previous != 0) {
        ret = 0;
        lh_delete(store->cert_table, object);
        func_00541DB8(object);
        func_004FAD28((s32)object);
        lh_insert(store->cert_table, previous);
        ERR_put_error(0xB, 0xE8, 0x9B, 0, 0);
    }
    crypto_lock(0xA, 0xB, x509_store_source_path, 0x57);
    return ret;
}
