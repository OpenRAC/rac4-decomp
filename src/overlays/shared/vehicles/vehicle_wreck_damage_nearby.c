#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x4A];
    s16 crate_wait;
    u8 pad4C[0x90 - 0x4C];
    f32 damage;
} ObjectState;

typedef struct {
    u8 pad00[0xC];
    f32 extent;
    u8 pad10[0xAC - 0x10];
    ObjectState *vars;
    u8 padB0[0x50];
} PoolObject;

extern PoolObject *moby_array;
extern s32 game_frame_count;
extern vu0_q vehicle_bounding_sphere(PoolObject *object);
extern s32 damage_mobys_in_disc(PoolObject *object, vu0_q vector, s16 *index, f32 w, f32 scale);

/* Every tenth frame, staggered by the moby's place in the array, sizes the moby's bounds from
   its sphere and damages what stands in it. Returns the number of hits, or 0. */
s32 vehicle_wreck_damage_nearby(PoolObject *object)
{
    s32 staggered_frame = (object - moby_array) + game_frame_count;
    vu0_q sphere;
    ObjectState *state;
    f32 radius;

    if (staggered_frame % 10 > 0)
        return 0;

    sphere = vehicle_bounding_sphere(object);
    radius = vec_w(sphere);
    state = object->vars;
    object->extent = radius * 1024.0f * 1.5f;
    return damage_mobys_in_disc(object, sphere, &state->crate_wait, radius, state->damage);
}
