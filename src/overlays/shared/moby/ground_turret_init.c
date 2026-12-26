#include "common.h"
#include "names/levels.h"

extern void func_00591C70(void *object, s32 arg1);
extern u8 *func_L00_005DD000(s32, s32);
extern void func_L00_005E7538(void *, s32, f32);
extern void func_L00_005F1180(void *, void *);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern void moby_unit_enable(u8 *obj);

/* Resets two pvar timers and the collision helpers, spawns and attaches a moby of class 0x2007
   once (kept at pvar 0x2C0), and sets state 1. */
void ground_turret_init(u8 *moby) {
    u8 *pvars;
    u8 *child;
    f32 t;

    pvars = *(u8 **)(moby + 0xAC);
    t = *(f32 *)(moby + 0xF8);
    *(s32 *)(pvars + 0x2BC) = 0;
    *(f32 *)(pvars + 0x2A4) = t;
    func_L00_005E7538(moby, 0, *(f32 *)(pvars + 0x2BC));
    moby_unit_enable(moby);
    *(s32 *)(pvars + 0x19C) = 3;
    *(s32 *)(pvars + 0x194) = 0;
    if (*(u8 **)(pvars + 0x2C0) == 0) {
        child = func_L00_005DD000(0x2007, 0x80);
        *(u8 **)(pvars + 0x2C0) = child;
        if (child != 0) {
            func_L00_005F1180(child, moby);
        }
    }
    moby_set_state_level(moby, 1, -1);
    func_00591C70(moby, 0);
}
