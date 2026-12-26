#include "common.h"
#include "names/levels.h"

/* Stores the certificate type through the pointer and returns 1. */
s32 ssl_set_peer_cert_type(s32 *type_out, s32 type) {
    *type_out = type;
    return 1;
}
