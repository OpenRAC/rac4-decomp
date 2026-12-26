#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 D_00222010__pal;
extern s32 scene_glow_color_short;
extern f32 scene_glow_size;
extern f32 scene_glow_camera_offset;

extern void draw_camera_facing_square(u128, s32, f32, f32);

void scene_glow_draw_square(void *obj)
{
    draw_camera_facing_square(*(u128 *)&D_00222010__pal, scene_glow_color_short, scene_glow_size, scene_glow_camera_offset);
}
