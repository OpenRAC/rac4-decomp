/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void func_004FAD28(s32);
extern void func_00541DB8(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *func_L00_004F8A38(s32, void *);
extern void lh_delete(s32, void *);
extern s32 crypto_lock(s32, s32, void *, s32);
extern void *crypto_malloc(s32);
extern void x509_object_up_ref(void *);
extern char D_004B05B8[];

typedef struct P { s32 f0; s32 f4; } P;
typedef struct R { u8 pad[4]; s32 f4; } R;

/* Adds a certificate to the store under a lock, taking a reference. If an equal entry already
   exists it restores it, records an error and returns 0; returns 1 on success. */
s32 X509_STORE_add_cert(R *store, s32 cert) {
    s32 ret = 1;
    P *object;
    void *previous;
    if (cert == 0) return 0;
    object = crypto_malloc(8);
    if (object == 0) {
        ERR_put_error(0xB, 0xE8, 0x21, 0, 0);
        return 0;
    }
    object->f4 = cert;
    object->f0 = 1;
    crypto_lock(9, 0xB, D_004B05B8, 0x48);
    x509_object_up_ref(object);
    previous = func_L00_004F8A38(store->f4, object);
    if (previous != 0) {
        ret = 0;
        lh_delete(store->f4, object);
        func_00541DB8(object);
        func_004FAD28((s32)object);
        func_L00_004F8A38(store->f4, previous);
        ERR_put_error(0xB, 0xE8, 0x9B, 0, 0);
    }
    crypto_lock(0xA, 0xB, D_004B05B8, 0x57);
    return ret;
}
