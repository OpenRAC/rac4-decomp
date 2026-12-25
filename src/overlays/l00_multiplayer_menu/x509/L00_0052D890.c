/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* A record that releases its object when its type is 1. */
typedef struct {
    s32 type;
    s32 *object;
} MenuCertificateRecord;

extern void X509_free(s32 *);
extern void crypto_free(MenuCertificateRecord *);

/* Releases the record's object if it has one of type 1, then the record. */
void func_L00_0052D890(MenuCertificateRecord *record)
{
    if (record->type == 1) {
        X509_free(record->object);
    }
    crypto_free(record);
}
