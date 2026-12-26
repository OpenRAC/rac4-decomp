/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"

typedef struct {
    f32 f0;
    f32 f4;
    u8 pad08[0x18];
    f32 f20;
} PalArenaEffectState;

typedef struct {
    u8 pad00[0x32];
    s16 height;
    u8 pad34[0x78];
    PalArenaEffectState *state;
} PalArenaEffectObject;

extern u8 draw_camera_l41[];
extern s32 effect_sphere_is_visible(void *context, const f32 *position, f32 radius, f32 value);
extern void light_disc_draw(void *obj, f32 scale);
extern void light_cone_draw(void *obj, f32 arg1, f32 arg2);

static inline s32 query_arena_effect(PalArenaEffectObject *obj, PalArenaEffectState *state) {
    return effect_sphere_is_visible(draw_camera_l41, &state->f20, (f32)obj->height, state->f4 * 2.0f);
}

/* Draws the disc fully and the cone from the timer value down to 0, when the sphere is visible. */
void drop_beam_draw_fall(PalArenaEffectObject *moby) {
    PalArenaEffectState *vars = moby->state;

    if (vars == NULL || query_arena_effect(moby, vars) == -1) {
        return;
    }
    light_disc_draw(moby, 1.0f);
    light_cone_draw(moby, vars->f0, 0.0f);
}

/* Draws the disc fully and the cone from 1 to the timer value, when the sphere is visible. */
void drop_beam_draw_landed(PalArenaEffectObject *moby) {
    PalArenaEffectState *vars = moby->state;
    f32 scale;

    if (vars == NULL || query_arena_effect(moby, vars) == -1) {
        return;
    }
    scale = 1.0f;
    light_disc_draw(moby, scale);
    light_cone_draw(moby, scale, vars->f0);
}
