#include "common.h"
#include "names/levels.h"

extern void beam_weapon_set_target_slot(void *arg0, s32 arg1, s32 arg2, s16 arg3);
extern void beam_weapon_clear_target_slot(u8 *object, s32 slot);

/* Copies the values of pvar slot `slot` into another slot, then clears the source slot. */
void beam_weapon_move_target_slot(u8 *moby, s32 dest_slot, s32 slot) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    s32 *p32 = (s32 *)(pvars + slot * 4 + 0x20);
    s16 *p16 = (s16 *)(pvars + slot * 2 + 0x10);
    beam_weapon_set_target_slot(moby, dest_slot, *p32, *p16);
    beam_weapon_clear_target_slot(moby, slot);
}
