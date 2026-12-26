/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0xC]; void (*release)(void); } Certificate;
extern Certificate *ssl_builtin_certificate;
/* Releases a certificate through its own release routine and forgets the built-in one if it is
   that. */
void cert_destroy(Certificate *certificate) {
    if (certificate != 0 && certificate->release != 0) {
        certificate->release();
        if (certificate == ssl_builtin_certificate) {
            ssl_builtin_certificate = 0;
        }
    }
}
