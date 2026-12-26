#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern u8 moby_class_slot_table_l41[];
extern s32 moby_class_defs_l41[];

/* Gives a moby another class: stores the class id, looks up its class index byte and stores the
   class pointer. From rac3-decomp's func_L40_004224A0, constants adapted. */
void moby_set_class(u8 *moby, s32 class_id) {
    u8 class_index;
    *(s16 *)(moby + 188) = class_id;
    class_index = moby_class_slot_table_l41[(s16)class_id];
    moby[34] = class_index;
    *(s32 *)(moby + 36) = moby_class_defs_l41[moby[34]];
}
