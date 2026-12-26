#include "common.h"
#include "names/levels.h"

extern u8 D_0049FE80[];

/* Returns one of the digest method descriptors registered at startup. */
u32 evp_md5_rsa(void) {
    return (u32)D_0049FE80;
}
