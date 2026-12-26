/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004C50B8. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    s32 type;
    u8 pad04[8];
    void *rsa;
} MenuPrivateKey;

typedef struct {
    void *certificate;
    MenuPrivateKey *privateKey;
} MenuCertificateSlot;

typedef struct {
    u8 pad00[4];
    MenuCertificateSlot *active;
    s32 valid;
    u8 pad0C[0x34];
    MenuCertificateSlot keys[5];
} MenuCertificateStore;

extern void *ssl_dispatch_public_key_pal(void *);
extern s32 ssl_cert_type(void *, void *);
extern void ssl_copy_key_parameters_pal(void *, void *);
extern void err_clear_error_pal(void);
extern s32 func_L00_00526EF0(void *);
extern s32 ssl_dispatch_key_check_pal(void *, void *);
extern void ssl_dispatch_key_free(void *);
extern void ssl_dispatch_cert_free(void *);
extern void ssl_dispatch_cert_retain(void *);
extern void ERR_put_error_pal(s32, s32, s32, const char *, s32);

/* Puts a certificate in the slot for its key type, dropping a private key that does not match
   it, and makes that slot current. Returns 1, or 0 on an unsupported certificate. */
s32 ssl_set_cert(MenuCertificateStore *store, void *certificate)
{
    void *publicKey;
    s32 index;
    s32 discardKey = 0;

    publicKey = ssl_dispatch_public_key_pal(certificate);
    if (publicKey == NULL) {
        ERR_put_error_pal(0x14, 0xBF, 0x10C, NULL, 0);
        return 0;
    }
    index = ssl_cert_type(certificate, publicKey);
    if (index < 0) {
        ERR_put_error_pal(0x14, 0xBF, 0xF7, NULL, 0);
        return 0;
    }
    if (store->keys[index].privateKey != NULL) {
        ssl_copy_key_parameters_pal(publicKey, store->keys[index].privateKey);
        err_clear_error_pal();
        if ((store->keys[index].privateKey->type != 6 ||
             !(func_L00_00526EF0(store->keys[index].privateKey->rsa) & 1)) &&
            !ssl_dispatch_key_check_pal(certificate, store->keys[index].privateKey)) {
            if (index == 3 || index == 4) {
                index = index == 3 ? 4 : 3;
                if (store->keys[index].privateKey != NULL &&
                    !ssl_dispatch_key_check_pal(certificate, store->keys[index].privateKey)) {
                    discardKey = 1;
                }
            } else {
                discardKey = 1;
            }
        }
    }
    if (discardKey) {
        ssl_dispatch_key_free(store->keys[index].privateKey);
        store->keys[index].privateKey = NULL;
    }
    if (store->keys[index].certificate != NULL) {
        ssl_dispatch_cert_free(store->keys[index].certificate);
    }
    ssl_dispatch_cert_retain(certificate);
    store->keys[index].certificate = certificate;
    store->active = &store->keys[index];
    store->valid = 0;
    return 1;
}
