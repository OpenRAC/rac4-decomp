#include "common.h"
#include "names/levels.h"

extern void func_L00_005E7538(void *, s32, f32);
extern void moby_set_state_level(void *, s32, s32);
s32 two_leaf_door_spawn_part(void *);

/* Reset the state record, copy its current field, and advance the object. */
s32 two_leaf_door_init_l14(void *object) {
    void *state = *(void **)((u8 *)object + 0xAC);
    if (state != 0) {
        *(s32 *)((u8 *)state + 0) = 0;
        *(s32 *)((u8 *)state + 0x14) = -1;
        *(s32 *)((u8 *)state + 0x18) = two_leaf_door_spawn_part(object);
        *(s32 *)((u8 *)state + 0x1C) = two_leaf_door_spawn_part(object);
    }
    *(s32 *)((u8 *)object + 0x98) = *(s32 *)(*(u8 **)((u8 *)object + 0x24) + 0x10);
    func_L00_005E7538(object, 0, 0.0f);
    moby_set_state_level(object, 2, 0);
    return 1;
}
