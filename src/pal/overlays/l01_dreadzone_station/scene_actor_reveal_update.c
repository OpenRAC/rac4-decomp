/* cflags: -G16 */
#include "pal/station_effect_timers.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u128 x10;
    u8 pad20[3];
    u8 alpha;
    u8 pad24[0x31 - 0x24];
    u8 x31;
    u8 pad32[2];
    u16 mode_flags;
} Moby;

typedef struct {
    u8 pad0[0x74];
    s32 x74;
    u8 pad78[0x1F0 - 0x78];
    Moby *x1F0;
} Arena;

extern Arena scripted_scene;
s32 scene_actor_reveal_ticks = 0;

extern void spark_spawn_outward(u128, f32);
extern void spark_spawn_inward(u128, f32);
extern s32 timer_tick_pal(s32 *);

void scene_actor_reveal_update(void) {
    s32 i;

    scripted_scene.x1F0->mode_flags |= 0x2000;
    if (scripted_scene.x74 == 0x10B) {
        scene_actor_reveal_ticks = 0x32;
    }
    if (view_flash_intensity[0] >= 0.0f) {
        view_flash_intensity[0] = view_flash_intensity[0] - 0.05f;
    }
    if (scene_actor_reveal_ticks == 0) {
        if (scripted_scene.x1F0->alpha != 0x7F) {
            scripted_scene.x1F0->alpha += 4;
        }
    }
    if (scene_actor_reveal_ticks > 0) {
        scripted_scene.x1F0->x31 = 0;
        scripted_scene.x1F0->alpha = 0;
        if (scripted_scene.x74 % 10 == 0) {
            for (i = 0; i < 200; i++) {
                spark_spawn_outward(scripted_scene.x1F0->x10, 1.0f);
            }
        }
        for (i = 0; (f32)i < (f32)((0x4B - scene_actor_reveal_ticks) / 8) * 0.5f; i++) {
            spark_spawn_inward(scripted_scene.x1F0->x10, 1.0f);
        }
        if (timer_tick_pal(&scene_actor_reveal_ticks)) {
            view_flash_intensity[0] = 0.6f;
            scripted_scene.x1F0->x31 = 1;
            scripted_scene.x1F0->alpha = 3;
        }
    }
}
