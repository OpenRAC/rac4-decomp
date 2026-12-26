/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern f32 camera_fov_tangent[];
extern f32 lod_distance_scale;
extern f32 lod_blend_distances[];
extern void lod_update_blend_matrix(void);

/* Sets the three detail distances to 6, 4 and 2 times the distance scale, multiplied by 0.62
   over the field of view's tangent, kept within 1 to 4 (or by 1 when the argument is set), then
   rebuilds the blend matrix. */
void lod_set_distances_for_zoom(s32 arg0)
{
    f32 scale = 0.62f / camera_fov_tangent[0];
    f32 base;

    scale = MIN(MAX(scale, 1.0f), 4.0f);
    if (arg0 != 0) {
        scale = 1.0f;
    }
    base = lod_distance_scale;
    lod_blend_distances[0] = base * (scale * 6.0f);
    lod_blend_distances[1] = base * (scale * 4.0f);
    lod_blend_distances[2] = (base + base) * scale;
    lod_update_blend_matrix();
}
