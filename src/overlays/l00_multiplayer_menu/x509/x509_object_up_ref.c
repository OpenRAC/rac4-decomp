/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void x509_add_reference(s32);

/* Adds a reference to the certificate held by a store object of type 1. */
void x509_object_up_ref(s32 *object) {
    if (*object == 1) {
        x509_add_reference(object[1]);
    }
}
