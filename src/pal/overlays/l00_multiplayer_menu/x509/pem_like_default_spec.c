#include "common.h"
#include "names/pal/levels.h"

extern u8 D_004A31D8[];

/* Returns the address of the default decoder specification. */
void *pem_like_default_spec(void) {
    return D_004A31D8;
}
