#include "common.h"
#include "names/levels.h"

/* Returns the BIO that the connection reads from, probably. */
s32 ssl_get_rbio(void *ssl) {
    return *(s32 *)((u8 *)ssl + 12);
}
