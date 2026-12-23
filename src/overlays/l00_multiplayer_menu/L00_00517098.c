/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    u32 length;
    s32 type;
    s32 data;
} Asn1Integer;
typedef struct {
    s32 type;
    s32 reserved;
    u64 length;
    s32 data;
} CertificateValue;
extern Asn1Integer *func_L00_0052D4B0(void *);

/* Expose the certificate serial number in out as a borrowed ASN.1 value.
 * Return 1 if available. */
s32 func_L00_00517098(void *certificate, CertificateValue *out) {
    Asn1Integer *serial;
    s32 ok = 0;

    serial = func_L00_0052D4B0(certificate);
    if (serial != 0 && out != 0) {
        out->length = serial->length;
        out->data = serial->data;
        out->type = serial->type;
        ok = 1;
    }
    return ok;
}
