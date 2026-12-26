#include "common.h"
#include "names/level_00.h"

extern u8 ssl3_method_table[];

/* Returns the address of `ssl3_method_table`. */
u32 func_L00_004FE258(void) {
    return (u32)ssl3_method_table;
}
