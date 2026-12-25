#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_message_types[];

/* Returns the message type table entry for this index, or 0 when the index is 57 or more. */
void *mp_message_type_get(u32 type_index) {
    void *var_v1;

    var_v1 = NULL;
    if (type_index < 0x39U) {
        var_v1 = (void *)((type_index * 0x10) + (u8 *)mp_message_types);
    }
    return var_v1;
}
