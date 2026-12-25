/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    void *p;
    s32 eos;
    s32 error;
    s32 inf;
    s32 tag;
    s32 xclass;
    s64 slen;
    void *max;
    void *q;
    void **pp;
    s32 line;
} Type1;

typedef struct {
    s32 valid;
    void *cert_info;
    s32 signature_algorithm;
    s32 signature;
    s32 unk10;
    s32 references;
    s32 name;
} X509Certificate;

extern s64 ERR_put_error();
extern void *crypto_malloc(s32);
extern void *X509_CINF_new(void);
extern void *ASN1_STRING_type_new(s32 arg0);
extern s32 func_L00_005423D8(void);

/* Allocates an empty certificate with one reference and new info, algorithm and signature
   objects. Returns it, or null on failure. */
void *X509_new(void) {
    X509Certificate *certificate;
    void *signature;

    Type1 c;

    certificate = crypto_malloc(0x1C);
    if (certificate == 0) {
        c.line = 0x52;
        ERR_put_error(0xD, 0xD5, 0x21, 0, 0);
        return 0;
    }
    certificate->valid = 0;
    certificate->unk10 = 0;
    certificate->name = 0;
    certificate->references = 1;
    certificate->cert_info = X509_CINF_new();
    if (certificate->cert_info == 0) return 0;
    certificate->signature_algorithm = func_L00_005423D8();
    if (certificate->signature_algorithm == 0) return 0;
    signature = ASN1_STRING_type_new(3);
    certificate->signature = signature;
    return signature == 0 ? 0 : certificate;
}
