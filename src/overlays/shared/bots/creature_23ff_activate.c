#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern void func_L00_005E7538(void *, s32, f32);
extern void cuboid_group_pick_point(void *, void *, s32);
extern void moby_set_state_level(void *, s32, s32);
extern void moby_unit_enable(void *);
extern u8 *level_areas;

// Save the object's transform and choose an action from its six event bytes.
void creature_23ff_activate(void *object) {
    u8 *linked = *(u8 **)((u8 *)object + 0xAC);
    u8 *events;
    s32 index;

    *(u128 *)(linked + 0x4C0) = *(u128 *)((u8 *)object + 0x10);
    func_L00_005E7538(object, 0, 0.0f);
    moby_unit_enable(object);
    *(s32 *)(linked + 0x334) = 0;
    *(s32 *)(linked + 0x33C) = 3;
    events = linked + 0x484;
    for (index = 0; index < 6; index++) {
        if (events[index] == 10) {
            s32 count = *(s32 *)(linked + 0x80);
            u8 *base = level_areas;
            s32 offset = count * 0x30 + 0x20;
            cuboid_group_pick_point(base + offset, linked + 0x4D0, 0);
            moby_set_state_level(object, 7, -1);
            return;
        }
    }
    moby_set_state_level(object, 1, -1);
}
