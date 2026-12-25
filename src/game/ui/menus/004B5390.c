#include "common.h"
#include "names/game_data.h"

typedef struct State {
    u8 prefix[0x1C];
    f32 offset;
    u8 middle[0x14];
    s32 mode;
} State;
extern State meter_overlay_state;
extern s32 D_00221758;
extern s32 func_00497810(u32 index);
extern void func_00501638(s32 *group, s32 type, s32 owner);
extern s32 func_00505B70(s32 index, s32 handle);

/* Instantiates the meter layout variant that matches the screen layout, sets its offset and
   mode, and stores it in context slot 10. */
void func_004B5390(void)
{
    switch (func_00497810(0)) {
    case 0:
    case 2:
        func_00501638(&D_00221758, 0x11, -1);
        meter_overlay_state.mode = 2;
        meter_overlay_state.offset = 0.1f;
        break;
    case 1:
    case 3:
    case 4:
        func_00501638(&D_00221758, 0x12, -1);
        meter_overlay_state.offset = -0.4f;
        meter_overlay_state.mode = 0;
        break;
    }
    func_00505B70(10, D_00221758);
}
