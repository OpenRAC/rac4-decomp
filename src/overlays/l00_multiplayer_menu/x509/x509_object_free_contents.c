/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void X509_free(s32);

/* Frees the certificate held by a store object of type 1. */
void x509_object_free_contents(s32 *object) {
    if (*object == 1) {
        X509_free(object[1]);
    }
}
