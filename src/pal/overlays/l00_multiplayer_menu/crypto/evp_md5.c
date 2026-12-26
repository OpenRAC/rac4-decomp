#include "common.h"
#include "names/pal/levels.h"

extern u8 D_0049FEC8[];

/* Returns one of the digest method descriptors registered at startup. */
void *evp_md5(void) {
    return D_0049FEC8;
}
