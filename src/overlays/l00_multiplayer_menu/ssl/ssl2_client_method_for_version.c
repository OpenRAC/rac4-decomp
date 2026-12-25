#include "common.h"
#include "names/levels.h"

// Return func_004FBD90() for version == 2, else 0.

extern void *func_004FBD90(void);

/* Returns the SSLv2 client method for version 2, else null. */
void *ssl2_client_method_for_version(s32 version) {
    if (version != 2) {
        return NULL;
    }
    return func_004FBD90();
}
