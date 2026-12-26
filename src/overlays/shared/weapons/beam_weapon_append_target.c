#include "common.h"
#include "names/levels.h"

void beam_weapon_set_target_slot(void *, s32, s32, s32);

// Run `beam_weapon_set_target_slot` with the linked object's counter byte (+4) and the two
// parameters, then increment the counter.
void beam_weapon_append_target(u8 *object, s32 param_a, s32 param_b) {
    u8 *linked = *(u8 **)(object + 0xAC);
    beam_weapon_set_target_slot(object, linked[4], param_a, param_b);
    linked[4]++;
}
