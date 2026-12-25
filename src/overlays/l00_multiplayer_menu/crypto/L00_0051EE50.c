#include "common.h"
#include "names/level_00.h"

extern u8 rsa_method_table[];

/* Returns the built-in RSA method table. */
u32 func_L00_0051EE50(void) {
    return (u32)rsa_method_table;
}
