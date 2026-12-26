#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 ssl3_method_table[];

/* Returns the address of `ssl3_method_table`. */
u32 ssl3_base_method(void) {
    return (u32)ssl3_method_table;
}
