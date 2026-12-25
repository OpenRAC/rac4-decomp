/* cflags: -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef int u128 __attribute__((mode(TI)));
extern void moby_set_anim_frame(void *, s32, f32);
extern void func_L01_0056E200(void *, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_L01_005A8A28(void *);
extern u8 *D_00222C18;
extern f32 death_height;

// Save the object's transform and choose an action from its six event bytes.
void func_L01_0043A498(void *object) {
    u8 *linked = *(u8 **)((u8 *)object + 0xAC);
    u8 *events;
    s32 index;

    *(u128 *)(linked + 0x4C0) = *(u128 *)((u8 *)object + 0x10);
    moby_set_anim_frame(object, 0, 0.0f);
    func_L01_005A8A28(object);
    *(s32 *)(linked + 0x334) = 0;
    *(s32 *)(linked + 0x33C) = 3;
    if (*(f32 *)(linked + 0x2C8) == 0.0f) {
        f32 height = vu0_lane_z(*(vu0_q *)((u8 *)object + 0x10)) - 10.0f;
        *(f32 *)(linked + 0x2C8) = height > death_height ? death_height : height;
    }
    for (index = 0, events = linked + 0x484; index < 6; index++) {
        if (events[index] == 10) {
            s32 count = *(s32 *)(linked + 0x80);
            u8 *base = D_00222C18;
            s32 offset = count * 0x30 + 0x20;
            func_L01_0056E200(base + offset, linked + 0x4D0, 0);
            moby_set_state(object, 7, -1);
            return;
        }
    }
    moby_set_state(object, 1, -1);
}
