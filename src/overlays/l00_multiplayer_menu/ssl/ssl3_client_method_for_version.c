/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* PAL donor: src/pal/overlays/l00_multiplayer_menu/ssl/sslv3_client_method.c (02488f97). */
extern void *sslv3_client_method(void);

/* Returns the SSL 3 client method table for protocol version 0x300, and NULL for any other
   version. */
void *ssl3_client_method_for_version(s32 version) {
    if (version == 0x300) {
        return sslv3_client_method();
    }
    return NULL;
}
