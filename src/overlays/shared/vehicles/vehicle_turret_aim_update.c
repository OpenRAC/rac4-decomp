#include "common.h"
#include "names/levels.h"

extern f32 func_L00_005BD0D0(f32, f32);
extern void func_L00_005EA180(void *, s32, f32, f32);
extern void func_L00_005EA200(void *, void *, f32, f32, f32, f32, s32);

/* Turns the moby's gun angles: toward the driver's camera yaw while the driver holds the aim
   button, else toward the owner's stored heading, then eases both angles to the targets. */
void vehicle_turret_aim_update(u8 *moby) {
    u8 *vars;
    u8 *vehicle;
    u8 *driver;
    f32 f2;
    f32 r;

    vars = *(u8 **)(moby + 0xAC);
    vehicle = *(u8 **)(vars + 0x268);
    if (!(*(s32 *)(vehicle + 0x2D8) & 2)) {
        driver = *(u8 **)(vehicle + 0x2B8);
        if (driver != 0 && *(u8 *)(driver + 0x266D) == 0 && (*(s32 *)(*(u8 **)(driver + 0x2F28) + 0x14) & 4)) {
            r = func_L00_005BD0D0(*(f32 *)(moby + 0xF8), *(f32 *)(vehicle + 0x228));
            f2 = 10.0f;
            if (r > 0.7853982f) {
                f2 = 120.0f;
            }
            func_L00_005EA180(moby + 0xF8, 0, *(f32 *)(driver + 0x3A58), f2 * 0.017453292f * 0.016666668f);
        } else {
            r = func_L00_005BD0D0(*(f32 *)(moby + 0xF8), *(f32 *)(vehicle + 0x228));
            f2 = 10.0f;
            if (r > 0.7853982f) {
                f2 = 120.0f;
            }
            func_L00_005EA180(moby + 0xF8, 0, *(f32 *)(vehicle + 0x228), f2 * 0.017453292f * 0.016666668f);
        }
        if (!(*(s32 *)(vehicle + 0x2D8) & 2)) {
            return;
        }
    }
    func_L00_005EA200(moby + 0xF0, vars + 0x244, *(f32 *)(vehicle + 0x220), 0.008f, 0.1f, 4.16666698f, 0);
    func_L00_005EA200(moby + 0xF8, vars + 0x240, *(f32 *)(vehicle + 0x228), 0.008f, 0.1f, 4.16666698f, 0);
}
