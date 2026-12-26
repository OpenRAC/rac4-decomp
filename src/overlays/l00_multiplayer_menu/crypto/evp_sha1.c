#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 evp_sha1_digest[];

/* Returns one of the digest method descriptors registered at startup. */
u32 evp_sha1(void) {
    return (u32)evp_sha1_digest;
}
