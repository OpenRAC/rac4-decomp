/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"
extern void func_L00_00530B18(s32);
/* Frees the certificate held by a store object of type 1. */
void x509_object_free_contents(s32 *object) {
    if (*object == 1) {
        func_L00_00530B18(object[1]);
    }
}
