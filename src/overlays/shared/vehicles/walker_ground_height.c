/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"
extern f32 collision_ground_height(s32, s32, s32, f32, f32);
extern s32 collision_hit_material(void);
extern s32 surface_is_deep(s32);
extern s32 surface_is_burning(s32);
/* Returns the ground height under a position and writes its surface type (-1 and a height of 0
   when nothing is hit). Deep surface types are lowered by 16 units and burning ones by 0.3,
   never below 0. */
f32 walker_ground_height(s32 position, s32 *surface_out, f32 probe_up) {
    f32 height;
    s32 surface;
    height = collision_ground_height(position, 0, 0, probe_up, 4.0f);
    if (height == 0.0f) {
        if (surface_out != 0) *surface_out = -1;
        return 0.0f;
    }
    surface = collision_hit_material();
    if (surface_is_deep(surface)) {
        height -= 16.0f;
        height = height > 0.0f ? height : 0.0f;
    } else if (surface_is_burning(surface)) {
        height -= 0.3f;
        height = height > 0.0f ? height : 0.0f;
    }
    if (surface_out != 0) *surface_out = surface;
    return height;
}
