#include "common.h"
#include "names/levels.h"

extern u8 D_004A31D8[];

/* Returns the address of the default decoder specification. */
u32 pem_like_default_spec(void) {
    return (u32)D_004A31D8;
}
