#include "common.h"
#include "names/pal/levels.h"

extern u8 D_004A1890[];

/* Returns the built-in DH method table. */
void *dh_builtin_method(void) {
    return D_004A1890;
}
