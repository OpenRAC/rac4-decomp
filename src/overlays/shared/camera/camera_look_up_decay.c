/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division -ffast-math */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 distance;
    f32 weight;
} CameraLookUp;
typedef struct {
    u8 pad0[0x400];
    CameraLookUp t;
    u8 pad410[0x60];
} E_26B0;
extern E_26B0 cameras[];
f32 camera_look_up_weight_step = 0;

/* Clears the camera's look-up target for the next frame and, if none was set, lowers the look-up
   weight toward zero. */
void camera_look_up_decay(s32 player) {
    E_26B0 *camera = &cameras[player];
    CameraLookUp *look_up = (CameraLookUp *)((s32)camera + 0x400);
    look_up->distance = 10000.0f;
    if (look_up->unk4 == 0) {
        f32 weight = look_up->weight - camera_look_up_weight_step;
        look_up->weight = weight > 0.0f ? weight : 0.0f;
    } else {
        look_up->unk4 = 0;
    }
    look_up->unk0 = 0;
}
