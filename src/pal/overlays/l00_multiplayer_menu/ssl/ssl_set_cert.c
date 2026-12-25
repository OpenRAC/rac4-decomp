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

extern void *func_L00_004F80E0(void *);
extern s32 func_L00_00527A98(void *, void *);
extern void func_L00_005082C8(void *, void *);
extern void func_L00_0051A3C8(void);
extern s32 func_L00_00526EF0(void *);
extern s32 func_L00_004F86D8(void *, void *);
extern void func_L00_004F8720(void *);
extern void func_L00_004F7EA0(void *);
extern void func_L00_004F7FC0(void *);
extern void func_L00_004F89C8(s32, s32, s32, const char *, s32);

/* Puts a certificate in the slot for its key type, dropping a private key that does not match
   it, and makes that slot current. Returns 1, or 0 on an unsupported certificate. */
s32 ssl_set_cert(MenuCertificateStore *store, void *certificate)
{
    void *publicKey;
    s32 index;
    s32 discardKey = 0;

    publicKey = func_L00_004F80E0(certificate);
    if (publicKey == NULL) {
        func_L00_004F89C8(0x14, 0xBF, 0x10C, NULL, 0);
        return 0;
    }
    index = func_L00_00527A98(certificate, publicKey);
    if (index < 0) {
        func_L00_004F89C8(0x14, 0xBF, 0xF7, NULL, 0);
        return 0;
    }
    if (store->keys[index].privateKey != NULL) {
        func_L00_005082C8(publicKey, store->keys[index].privateKey);
        func_L00_0051A3C8();
        if ((store->keys[index].privateKey->type != 6 ||
             !(func_L00_00526EF0(store->keys[index].privateKey->rsa) & 1)) &&
            !func_L00_004F86D8(certificate, store->keys[index].privateKey)) {
            if (index == 3 || index == 4) {
                index = index == 3 ? 4 : 3;
                if (store->keys[index].privateKey != NULL &&
                    !func_L00_004F86D8(certificate, store->keys[index].privateKey)) {
                    discardKey = 1;
                }
            } else {
                discardKey = 1;
            }
        }
    }
    if (discardKey) {
        func_L00_004F8720(store->keys[index].privateKey);
        store->keys[index].privateKey = NULL;
    }
    if (store->keys[index].certificate != NULL) {
        func_L00_004F7EA0(store->keys[index].certificate);
    }
    func_L00_004F7FC0(certificate);
    store->keys[index].certificate = certificate;
    store->active = &store->keys[index];
    store->valid = 0;
    return 1;
}
