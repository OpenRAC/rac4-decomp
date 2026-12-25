#include "common.h"
#include "pal/level01_scene_data.h"
#include "vu0.h"

extern s32 D_0023F774[];
extern vu0_q D_L01_0021E390;
extern vu0_q *D_L01_0021E380;
vu0_q *D_L01_0021E3A0 = &D_L01_0021E390;
extern vu0_q *D_L01_0021E3C0;
extern vu0_q D_003B4130;
extern u8 D_003B40F0[];

/* Copies the position for the scene's current frame and makes the record around it the scene's second object. */
void func_L01_00530C70(void) {
    if (D_0023F774[0] >= 0x6D6) {
        D_003B4130 = *D_L01_0021E3C0;
    } else if (D_0023F774[0] < 0x50C) {
        D_003B4130 = *D_L01_0021E380;
    } else {
        D_003B4130 = *D_L01_0021E3A0;
    }
    D_0022FFA0.f4 = D_003B40F0;
}
