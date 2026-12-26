#include "common.h"
#include "names/pal/levels.h"

extern u8 D_004A18E0[];

/* Returns the built-in RSA method table. */
void *rsa_builtin_method(void) {
    return D_004A18E0;
}
