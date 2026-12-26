#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 angle_distance(f32, f32);
extern void angle_approach_directed(f32 *, s32, f32, f32);
extern f32 angle_spring_step(void *, void *, f32, f32, f32, f32, s32);

/* Turns the moby's gun angles: toward the driver's camera yaw while the driver holds the aim
   button, else toward the owner's stored heading, then eases both angles to the targets. */
void vehicle_turret_aim_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *s = *(u8 **)(vars + 0x268);
    u8 *t;
    f32 k;
    f32 r;

    if (!(*(s32 *)(s + 0x2D8) & 2)) {
        t = *(u8 **)(s + 0x2B8);
        if (t != 0 && t[0x266D] == 0 && (*(s32 *)(*(u8 **)(t + 0x2F28) + 0x14) & 4)) {
            r = angle_distance(*(f32 *)(moby + 0xF8), *(f32 *)(s + 0x228));
            k = 10.0f;
            if (r > 0.7853982f) {
                k = 120.0f;
            }
            angle_approach_directed((f32 *)(moby + 0xF8), 0, *(f32 *)(t + 0x3A58), k * 0.017453292f * 0.020000001f);
        } else {
            r = angle_distance(*(f32 *)(moby + 0xF8), *(f32 *)(s + 0x228));
            k = 10.0f;
            if (r > 0.7853982f) {
                k = 120.0f;
            }
            angle_approach_directed((f32 *)(moby + 0xF8), 0, *(f32 *)(s + 0x228), k * 0.017453292f * 0.020000001f);
        }
    }
    if (*(s32 *)(s + 0x2D8) & 2) {
        f32 a = 0.011520001f;
        f32 b = 0.14400001f;
        f32 c = 5.0000005f;

        angle_spring_step((f32 *)(moby + 0xF0), (f32 *)(vars + 0x244), *(f32 *)(s + 0x220), a, b, c, 0);
        angle_spring_step((f32 *)(moby + 0xF8), (f32 *)(vars + 0x240), *(f32 *)(s + 0x228), a, b, c, 0);
    }
}
