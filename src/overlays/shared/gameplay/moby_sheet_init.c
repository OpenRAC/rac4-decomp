#include "common.h"
#include "names/levels.h"

void func_L00_005DE048(void *, s32, void *);
f32 func_L00_005E6118(f32, f32);
void moby_set_state_level(u8 *object, s32 new_state, s32 param);

/* Object handler: advances the sub-object timer and pushes state 1. */
s32 moby_sheet_init(void *object)
{
    u8 *pvars;
    f32 random_value;

    pvars = (u8 *)(*(u8 **)((u8 *)object + 0xAC));
    if (pvars == 0) {
        if (*(u8 *)((u8 *)object + 0x20) == 0) {
            *(u8 *)((u8 *)object + 0x20) = *(u8 *)((u8 *)object + 0x20) + 1;
        }
        return 1;
    }
    if (*(u8 *)((u8 *)object + 0x20) != 0) {
        return 0;
    }
    random_value = func_L00_005E6118(0.01f, 0.14f);
    *(u32 *)(pvars + 0x18) = 0x7C;
    *(f32 *)(pvars + 0xC) = random_value;
    *(s32 *)(pvars + 0x4) = -1;
    func_L00_005DE048(object, 0, pvars + 0x30);
    moby_set_state_level((u8 *)object, 1, -1);
    return 1;
}
