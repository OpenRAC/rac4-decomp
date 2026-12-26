#include "common.h"
#include "names/levels.h"

/* Stores the verify callback at +0x10 of the certificate store and returns 1. */
s32 x509_store_set_verify_callback(u8 *store, s32 callback) {
    *(s32 *)(store + 0x10) = callback;
    return 1;
}
