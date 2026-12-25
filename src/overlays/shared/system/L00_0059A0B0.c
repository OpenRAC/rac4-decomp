#include "common.h"
#include "names/level_00.h"

extern u8 D_1EE600[][0x5C0];
extern s32 D_004C33F0[];
extern u8 D_171DEC[];
extern f32 D_00222190;
extern s32 is_multiplayer;

s32 func_L00_00599CA8(void *, void *);

/* Writes both actuator bytes of the eight controllers from the rumble routine's levels. The
   small motor is pulsed by accumulating its level and switching on each time the sum passes
   0xFF; it is left as it is while the pad's rumble is disabled or its view is faded out. */
void func_L00_0059A0B0(void) {
    struct { s32 a; u8 b; u8 pad[11]; } levels;
    s32 accumulator;
    s32 i;
    u8 *controller;
    f32 val;

    for (i = 0; i < 8; i++) {
        controller = D_1EE600[i];
        if (controller[0x559] != 0) {
            func_L00_00599CA8(&levels, controller);
            if (D_171DEC[i] != 0 && (is_multiplayer == 1 || (&D_00222190)[i] < 1.0f)) {
                accumulator = D_004C33F0[i] + levels.a;
                D_004C33F0[i] = accumulator;
                if (accumulator >= 0x100) {
                    controller[0x188] = 1;
                    D_004C33F0[i] = accumulator - 0xFF;
                } else {
                    controller[0x188] = 0;
                }
                controller[0x189] = levels.b;
            }
        } else {
            controller[0x188] = 0;
            controller[0x189] = 0;
        }
    }
}
