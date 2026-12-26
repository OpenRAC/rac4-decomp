/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

extern void *sslv2_client_method(void);
extern void *sslv3_client_method(void);
extern void *tlsv1_client_method(void);

/* Select the client method for SSLv2, SSLv3 or TLS 1.0 by version.
 * Return null if unsupported. */
void *sslv23_get_client_method(s32 version) {
    if (version == 2) {
        return sslv2_client_method();
    } else if (version == 0x300) {
        return sslv3_client_method();
    } else if (version == 0x301) {
        return tlsv1_client_method();
    } else {
        return 0;
    }
}
