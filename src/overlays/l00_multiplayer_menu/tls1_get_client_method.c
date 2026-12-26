/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

extern void *tlsv1_client_method(void);

/* Return the TLS 1.0 client method for version 0x301 or null. */
void *tls1_get_client_method(s32 version) {
    void *method;
    if (version == 0x301) {
        method = tlsv1_client_method();
    } else {
        method = 0;
    }
    return method;
}
