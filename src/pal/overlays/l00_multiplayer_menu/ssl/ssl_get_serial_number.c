/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u32 f0;
    s32 f4;
    s32 f8;
} Asn1Integer;

typedef struct {
    s32 f0;
    u8 pad04[4];
    u64 f8;
    s32 f10;
} PalMenuReadoutOutput;

typedef struct {
    void *encodedValue;
    Asn1Integer *value;
    u8 pad08[4];
    s32 issuer;
} X509CertInfo;

typedef struct {
    u8 pad00[4];
    X509CertInfo *slot;
} PalMenuReadoutOwner;

/* Returns the serial number of a certificate. */
Asn1Integer *x509_get_serial_number(PalMenuReadoutOwner *cert)
{
    return cert->slot->value;
}

s32 ssl_get_serial_number(PalMenuReadoutOwner *object, PalMenuReadoutOutput *out)
{
    s32 result = 0;
    Asn1Integer *data = x509_get_serial_number(object);
    if (data != NULL && out != NULL) {
        out->f8 = data->f0;
        out->f10 = data->f8;
        out->f0 = data->f4;
        result = 1;
    }
    return result;
}

extern s64 ASN1_INTEGER_get(void *encodedValue);

/* Returns the issuer name of a certificate. */
s32 x509_get_issuer_name(PalMenuReadoutOwner *cert)
{
    return cert->slot->issuer;
}

s64 x509_get_version(PalMenuReadoutOwner *object)
{
    return ASN1_INTEGER_get(object->slot->encodedValue);
}
