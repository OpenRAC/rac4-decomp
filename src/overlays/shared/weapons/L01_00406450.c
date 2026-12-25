#include "common.h"

extern s32 D_0021E824;
extern s32 func_0054A810(s32, s32);

/* Fills the spread, tilt, range and number of shots per side of a shock cannon blast, adjusted
   for the weapon's mod; the range is 20 when D_0021E824 is 1. */
void func_L01_00406450(u8 *hero, f32 *reach) {
    if (reach != 0) {
        reach[0] = 25.0f;
        reach[1] = 13.5f;
        reach[2] = 30.0f;
        if (D_0021E824 == 1) {
            reach[2] = 20.0f;
        }
        *(s32 *)(reach + 3) = 3;
        if (hero != 0) {
            if (func_0054A810(*(s32 *)(hero + 0x26E4), 3) == 3) {
                reach[0] += -11.0f;
                reach[2] += 4.0f;
            }
            if (func_0054A810(*(s32 *)(hero + 0x26E4), 3) == 2) {
                reach[0] += 16.0f;
                reach[1] += 10.0f;
                reach[2] += -3.0f;
                *(s32 *)(reach + 3) += 1;
            }
            if (D_0021E824 == 1) {
                reach[2] = 20.0f;
            }
        }
    }
}
