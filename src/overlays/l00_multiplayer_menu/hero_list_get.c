#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 hero_list[];

/* Returns the address of the table at `hero_list`. */
u32 hero_list_get(void) {
    return (u32)hero_list;
}
