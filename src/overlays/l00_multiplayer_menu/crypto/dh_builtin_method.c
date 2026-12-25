#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 dh_builtin_method_table[];

/* Returns the built-in DH method table. */
u32 dh_builtin_method(void) {
    return (u32)dh_builtin_method_table;
}
