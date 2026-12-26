#include "common.h"
#include "names/level_00.h"

extern u8 evp_md2_digest[];

/* Returns one of the digest method descriptors registered at startup. */
u32 func_L00_0051B478(void) {
    return (u32)evp_md2_digest;
}
