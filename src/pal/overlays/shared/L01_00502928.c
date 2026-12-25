#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x1C];
    f32 (*getA)(s32);
    u8 pad20[0x18];
    f32 (*getB)(s32);
} Ops;

extern s16 func_00472E70(s32, s32);
extern void func_L01_00595F50(u8 *, s32);
extern void scan_angles_pick_random(u128 *, u8 *);
extern f32 func_00454328(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 timer_tick_short(s16 *);
extern void func_L01_005028D8(u8 *);

// Per-frame step: the first time (flag bit 0 of +0xBE) clears +0x174, picks a random 2..4 into
// +0x1F6 and calls func_L01_00595F50(moby, 0). State 0 (+0x67), set up once through bit 0x20,
// waits until both angles from the ops at vars+0x204 are within 0.034906585 (2 degrees) of their
// targets, then calls func_L01_00595F50(moby, 1); state 1 waits out two random timers.
void func_L01_00502928(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u128 scan_angles;
    s32 first_time;
    u8 flags;
    f32 yaw_now;
    f32 pitch_now;

    flags = moby[0xBE];
    if ((flags ^ 1) & 1) {
        moby[0xBE] = flags | 1;
        first_time = 1;
    } else {
        first_time = 0;
    }
    if (first_time) {
        *(s32 *)(vars + 0x174) = 0;
        *(s16 *)(vars + 0x1F6) = func_00472E70(2, 4);
        func_L01_00595F50(moby, 0);
    }
    switch (moby[0x67]) {
    case 0:
        flags = moby[0xBE];
        if (!(flags & 0x20)) {
            moby[0xBE] = flags | 0x20;
            first_time = 1;
        } else {
            first_time = 0;
        }
        if (first_time) {
            scan_angles_pick_random(&scan_angles, moby);
            *(u128 *)(vars + 0x190) = scan_angles;
        }
        yaw_now = (*(Ops **)(vars + 0x204))->getA(*(s32 *)(vars + 0x1D8));
        if (angle_distance(yaw_now, func_00454328(*(f32 *)(vars + 0x178), *(f32 *)(vars + 0x198))) < 0.034906585f) {
            pitch_now = (*(Ops **)(vars + 0x204))->getB(*(s32 *)(vars + 0x1D8));
            if (angle_distance(pitch_now, func_00454328(*(f32 *)(vars + 0x174), *(f32 *)(vars + 0x194))) < 0.034906585f) {
                func_L01_00595F50(moby, 1);
            }
        }
        break;
    case 1:
        flags = moby[0xBE];
        if (!(flags & 0x20)) {
            moby[0xBE] = flags | 0x20;
            first_time = 1;
        } else {
            first_time = 0;
        }
        if (first_time) {
            *(s16 *)(vars + 0x1F4) = func_00472E70(0x11, 0x4B);
        }
        if (timer_tick_short((s16 *)(vars + 0x1F4)) != 0) {
            if (timer_tick_short((s16 *)(vars + 0x1F6)) != 0) {
                func_L01_005028D8(moby);
            } else {
                func_L01_00595F50(moby, 0);
            }
        }
        break;
    }
}
