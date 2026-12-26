#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 rsa_method_table[];

/* Returns the built-in RSA method table. */
u32 rsa_builtin_method(void) {
    return (u32)rsa_method_table;
}
