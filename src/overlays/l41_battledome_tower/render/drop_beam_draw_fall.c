/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

/* US port of the matched PAL arena effect wrapper. */

typedef struct {
    f32 f0;
    f32 radius;
    u8 pad08[0x18];
    f32 sphere_center;
} ArenaEffectState;

typedef struct {
    u8 pad00[0x32];
    s16 height;
    u8 pad34[0x78];
    ArenaEffectState *state;
} ArenaEffectObject;

extern u8 draw_camera_l41[];
extern s32 effect_sphere_is_visible(void *context, const f32 *position, f32 radius, f32 value);
extern void light_disc_draw(void *obj, f32 scale);
extern void light_cone_draw(void *obj, f32 arg1, f32 arg2);

static inline s32 query_arena_effect(ArenaEffectObject *obj, ArenaEffectState *state) {
    return effect_sphere_is_visible(draw_camera_l41, &state->sphere_center, (f32)obj->height, state->radius * 2.0f);
}

/* Draws the disc fully and the cone from the timer value down to 0, when the sphere is visible. */
void drop_beam_draw_fall(ArenaEffectObject *moby) {
    ArenaEffectState *vars = moby->state;

    if (vars == NULL || query_arena_effect(moby, vars) == -1) {
        return;
    }
    light_disc_draw(moby, 1.0f);
    light_cone_draw(moby, vars->f0, 0.0f);
}


