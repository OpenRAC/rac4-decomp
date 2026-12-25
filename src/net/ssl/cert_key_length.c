#include "common.h"
#include "names/net.h"

/* Returns the length of the certificate's public key. */
s32 cert_key_length(void *certificate) {
    return *(s32 *)((u8 *)certificate + 32);
}
