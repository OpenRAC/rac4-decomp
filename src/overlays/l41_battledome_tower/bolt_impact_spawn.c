/* cflags: -mno-split-addresses -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "pal/effect_0041B550.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern s32 explosion_spawn(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);
extern PalEffectQuad zero_vector;

/* Spawns the impact effect at pos when it is in view, with less detail the farther it is from the camera. */
void bolt_impact_spawn(PalEffectQuad *pos, f32 size, s32 unused, s32 color) {
    f32 seen[4] __attribute__((aligned(16)));

    if (camera_test_sphere(vu0_set_w(*(vu0_q *)pos, vu0_w_bits(0x3F000000)), 96.0f, seen) > 0) {
        if (seen[0] < 64.0f) {
            explosion_spawn(*pos, 0, 5, 0, 5, 5, 0, 0, size * 0.4f, 0.0f, 0.0f, 0.0f,
                          0, 0, 0, 0, 0, 0, 0x800, 0, color, color, color, color, color, color, color, color, color, 0, 0, 0, zero_vector);
        } else if (seen[0] < 256.0f) {
            explosion_spawn(*pos, 0, 2, 0, 0, 3, 0, 0, size * 0.4f, 0.0f, 0.0f, 0.0f,
                          0, 0, 0, 0, 0, 0, 0x800, 0, color, color, color, color, color, color, color, color, color, 0, 0, 0, zero_vector);
        } else {
            explosion_spawn(*pos, 0, 0, 0, 0, 2, 0, 0, size * 0.4f, 0.0f, 0.0f, 0.0f,
                          0, 0, 0, 0, 0, 0, 0x800, 0, color, color, color, color, color, color, color, color, color, 0, 0, 0, zero_vector);
        }
    }
}
