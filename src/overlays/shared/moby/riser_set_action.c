#include "common.h"
#include "names/levels.h"

extern void func_L00_005E75B0(void *, s32, s32, f32);
extern void moby_set_state_level(void *, s32, s32);

// Switch the object's +0x54 mode for the action (1-5; actions 2 and 4 also
// raise bit 4 of +0x55), then move it to the state given by the action (-1).
void riser_set_action(void *object, s32 action) {
    if ((u32)(action - 1) < 5) {
        switch (action) {
        case 1:
            if (*((u8 *)object + 0x54) != 1) func_L00_005E75B0(object, 1, 0, 0.0f);
            break;
        case 2:
            if (*((u8 *)object + 0x54) != 2) func_L00_005E75B0(object, 2, 0, 0.0f);
            *((u8 *)object + 0x55) |= 0x10;
            break;
        case 3:
            if (*((u8 *)object + 0x54) != 0) func_L00_005E75B0(object, 0, 0, 0.0f);
            break;
        case 4:
            if (*((u8 *)object + 0x54) != 3) func_L00_005E75B0(object, 3, 0, 0.0f);
            *((u8 *)object + 0x55) |= 0x10;
            break;
        case 5:
            if (*((u8 *)object + 0x54) != 0) func_L00_005E75B0(object, 0, 0, 0.0f);
            break;
        }
    }
    moby_set_state_level(object, action, -1);
}
