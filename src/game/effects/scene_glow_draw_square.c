/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef int u128 __attribute__((mode(TI)));

void draw_camera_facing_square(u128 value, s32 count, f32 first, f32 second);
extern u128 scene_glow_position_short[];
extern s32 scene_glow_color_short[];
extern f32 scene_glow_size_short[];
extern f32 scene_glow_camera_offset_short[];

/* Hand the 128-bit value at `scene_glow_position_short`, the word at `scene_glow_color_short` and the two constants to `draw_camera_facing_square`. */
void scene_glow_draw_square(void) {
    draw_camera_facing_square(scene_glow_position_short[0], scene_glow_color_short[0], scene_glow_size_short[0], scene_glow_camera_offset_short[0]);
}
