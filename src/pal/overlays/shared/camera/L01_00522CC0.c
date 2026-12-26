#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct {
    u8 pad0[80];
    u8 *current_camera;
    u8 pad54[1136 - 84];
} PlayerCamera;
extern PlayerCamera cameras[];
extern u8 *camera_find_by_class(s32 a0, s32 a1);

/* Sets two values in the pvars of a player's class 5 camera, using the current camera if it
   already is one. From rac3-decomp's func_L04_003FDBF0. */
void func_L01_00522CC0(s32 player, f32 first_value, f32 second_value) {
    PlayerCamera *camera = &cameras[player];
    u8 *p;
    if (*(s16 *)(camera->current_camera + 134) != 5) {
        p = camera_find_by_class(player, 5);
    } else {
        p = camera->current_camera;
    }
    p = *(u8 **)(p + 112) + 224;
    *(f32 *)(p + 68) = first_value;
    *(f32 *)(p + 72) = second_value;
}
