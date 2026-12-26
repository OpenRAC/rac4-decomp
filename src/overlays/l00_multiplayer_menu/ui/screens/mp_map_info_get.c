#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_map_info_table[];

/* Returns the address of the 16-byte entry at index in the table `mp_map_info_table`. */
s32 mp_map_info_get(s32 index) {
    return (s32)(mp_map_info_table + 16 * index);
}
