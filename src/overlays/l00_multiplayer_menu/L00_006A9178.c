#include "common.h"
#include "names/level_00.h"

extern u8 hero_list[];

/* Returns the address of the table at `hero_list`. */
u32 func_L00_006A9178(void) {
    return (u32)hero_list;
}
