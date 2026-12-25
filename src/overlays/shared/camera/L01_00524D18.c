#include "common.h"

extern s32 func_L01_00524DD0(void *);
extern u8 *D_222990;
extern u8 D_230280[];

/* When func_L01_00524DD0 accepts the moby, sets byte +0x2C of its slot state, clears a byte of
   the player's camera, sets the moby's +0x7E to 2 and two camera rates to 0.045. */
void func_L01_00524D18(u8 *moby) {
    s32 n = *(s32 *)(moby + 0x94) * 0x470;
    u8 *camera = D_230280 + n;
    u8 *state = *(u8 **)(D_222990 + (*(s16 *)(moby + 0x84) << 5) + 0x1C);

    if (func_L01_00524DD0(moby) != 0) {
        state[0x2C] = 1;
        camera[0x2B3] = 0;
        *(s16 *)(moby + 0x7E) = 2;
        *(f32 *)(D_230280 + *(s32 *)(moby + 0x94) * 0x470 + 0x2D8) = 0.045f;
        *(f32 *)(D_230280 + *(s32 *)(moby + 0x94) * 0x470 + 0x2C8) = 0.045f;
    }
}
