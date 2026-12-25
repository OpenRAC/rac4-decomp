#include "common.h"
#include "names/levels.h"

/* Returns the BIO that the connection writes to, probably. */
s32 ssl_get_wbio(void *ssl) {
    return *(s32 *)((u8 *)ssl + 16);
}
