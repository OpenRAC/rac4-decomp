/* cflags: @ee29-01 -O2 -G8 -Wa,-G0 */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x128];
    f32 blend_rate;
    f32 blend_progress;
    u8 pad130[0x340];
} Camera;

/* Reset the per-player interpolation and set its rate. */
extern u8 cameras[];
extern f32 camera_blend_weights[2];

/* Starts a blend for a player's camera: sets its weight to 1, its progress to 0 and its rate to
   1 / duration. */
void camera_start_blend(s32 player, f32 duration)
{
    Camera *camera = (Camera *)(cameras + player * (s32)sizeof(Camera));
    f32 *weight = &camera_blend_weights[player];
    f32 rate = 1.0f / duration;

    *weight = 1.0f;
    camera->blend_progress = 0.0f;
    camera->blend_rate = rate;
}
