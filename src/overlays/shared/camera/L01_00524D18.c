#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 camera_player_is_giving_input(void *);
extern u8 *level_camera_records_short;
extern u8 cameras_short[];

/* When `camera_player_is_giving_input` accepts the moby, sets byte +0x2C of its slot state, clears a byte of
   the player's camera, sets the moby's +0x7E to 2 and two camera rates to 0.045. */
void func_L01_00524D18(u8 *moby) {
    s32 n = *(s32 *)(moby + 0x94) * 0x470;
    u8 *camera = cameras_short + n;
    u8 *state = *(u8 **)(level_camera_records_short + (*(s16 *)(moby + 0x84) << 5) + 0x1C);

    if (camera_player_is_giving_input(moby) != 0) {
        state[0x2C] = 1;
        camera[0x2B3] = 0;
        *(s16 *)(moby + 0x7E) = 2;
        *(f32 *)(cameras_short + *(s32 *)(moby + 0x94) * 0x470 + 0x2D8) = 0.045f;
        *(f32 *)(cameras_short + *(s32 *)(moby + 0x94) * 0x470 + 0x2C8) = 0.045f;
    }
}
