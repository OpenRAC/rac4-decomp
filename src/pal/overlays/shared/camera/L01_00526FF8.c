#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern s32 D_00222A90;
extern u8 cameras[];
extern s32 camera_player_is_giving_input(void *object);

/* When `camera_player_is_giving_input` accepts the moby, sets byte +0x2C of its slot state, clears a byte of
   the player's camera, sets the moby's +0x7E to 2 and two camera rates to 0.045. */
void func_L01_00526FF8(void *object) {
    u8 *obj = object;
    u32 pool = (u32)D_00222A90;
    u32 index = (u32)*(s32 *)(obj + 0x94);
    s32 slot = *(s16 *)(obj + 0x84);
    u8 *linked = *(u8 **)((u8 *)pool + ((u32)slot << 5) + 0x1C);
    u8 *entry = cameras + index * 0x470U;

    if (camera_player_is_giving_input(object) != 0) {
        linked[0x2C] = 1;
        entry[0x2B3] = 0;
        *(s16 *)(obj + 0x7E) = 2;
        *(f32 *)(cameras + (u32)*(s32 *)(obj + 0x94) * 0x470U + 0x2D8) = 0.045f;
        *(f32 *)(cameras + (u32)*(s32 *)(obj + 0x94) * 0x470U + 0x2C8) = 0.045f;
    }
}
