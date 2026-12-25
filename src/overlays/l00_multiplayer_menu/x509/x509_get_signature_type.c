#include "common.h"
#include "names/levels.h"

// Call `evp_pkey_type` on what `obj_obj2nid` returns for +0x0 of the object at +0x8.

typedef struct Type2 {
    s32 f0;
} Type2;

typedef struct Type1 {
    char _p0[0x8];
    Type2 * f8;
} Type1;

extern s32 obj_obj2nid(s32 arg0);
extern void evp_pkey_type(s32 arg0);

/* Looks up the key type of the certificate's signature algorithm; the result is not returned. */
void x509_get_signature_type(Type1 *cert) {
    evp_pkey_type(obj_obj2nid(cert->f8->f0));
}
