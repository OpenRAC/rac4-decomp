#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 joint_modifier_slots[];
void func_L00_005DDEA0(s32, void *);

// Release the entry for index (when below 0x40, 0x50 bytes each in `joint_modifier_slots`):
// run func_L00_005DDEA0 on its +0x40 handle and entry, then clear the handle.
void joint_modifier_slot_release(s32 index) {
    u8 *entry;
    if ((u32)index >= 0x40) return;
    entry = joint_modifier_slots + index * 0x50;
    func_L00_005DDEA0(*(s32 *)(entry + 0x40), entry);
    *(s32 *)(entry + 0x40) = 0;
}
