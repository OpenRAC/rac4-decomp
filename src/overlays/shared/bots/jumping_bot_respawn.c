#include "common.h"
#include "names/levels.h"

extern void jumping_bot_apply_part_mask(u8 *object);
extern void jumping_bot_update_loadout_flag();
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern void moby_unit_enable(u8 *obj);

// Reset linked fields, run update calls and set state 2.
void jumping_bot_respawn(u8 *object) {
    u8 *linked = *(u8 **)(object + 0xAC);

    *(s16 *)(linked + 0x4FE) = -1;
    linked[0x503] = 0;
    linked[0x500] = 0;
    linked[0x485] = 0;
    jumping_bot_update_loadout_flag();
    jumping_bot_apply_part_mask(object);
    moby_unit_enable(object);
    moby_set_state_level(object, 2, 2);
}
