/* cflags: -G16 */
#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Moby {
    u8 _p0[0x10];
    u128 x10;
    u8 _p20[3];
    u8 alpha;
    u8 _p24[0x31 - 0x24];
    u8 x31;
} Moby;

typedef struct ScriptedScene {
    u8 _p0[0x74];
    s32 frame;
    u8 _p78[0x1F0 - 0x78];
    Moby *revealed_actor;
    u8 _p1F4[0x1FC - 0x1F4];
    Moby *second_actor;
} ScriptedScene;

extern ScriptedScene scripted_scene;
s32 scene_actor_reveal_ticks = 0;
extern f32 view_flash_intensity[4];

extern void scripted_scene_moby_pulse_color(s32, s32, s32, s32);
extern void spark_spawn_outward(u128, f32);
extern void spark_spawn_inward(u128, f32);
extern s32 timer_tick(s32 *);

/* Fades the station effect timer and spawns its particles while the countdown runs. */
void scene_flash_fade_and_actor_reveal(void)
{
    s32 i;

    scripted_scene_moby_pulse_color(2, 0x5A, 0, 0);
    if (scripted_scene.frame == 1) {
        scene_actor_reveal_ticks = 0x3C;
    }
    if (view_flash_intensity[0] >= 0.0f) {
        view_flash_intensity[0] -= 0.05f;
    }
    if (scene_actor_reveal_ticks == 0) {
        if (scripted_scene.revealed_actor->alpha != 0x7F) {
            scripted_scene.revealed_actor->alpha += 4;
        }
        scripted_scene.second_actor->alpha = scripted_scene.revealed_actor->alpha;
    }
    if (scene_actor_reveal_ticks > 0) {
        scripted_scene.revealed_actor->x31 = 0;
        scripted_scene.revealed_actor->alpha = 0;
        scripted_scene.second_actor->x31 = 0;
        scripted_scene.second_actor->alpha = 0;
        if (scripted_scene.frame % 10 == 0) {
            for (i = 199; i >= 0; i--) {
                spark_spawn_outward(scripted_scene.revealed_actor->x10, 1.0f);
            }
        }
        for (i = 0; i < ((90 - scene_actor_reveal_ticks) / 8) * 0.5f; i++) {
            spark_spawn_inward(scripted_scene.revealed_actor->x10, 1.0f);
        }
        if (timer_tick(&scene_actor_reveal_ticks) != 0) {
            view_flash_intensity[0] = 0.6f;
            scripted_scene.revealed_actor->x31 = 1;
            scripted_scene.revealed_actor->alpha = 3;
            scripted_scene.second_actor->x31 = 1;
            scripted_scene.second_actor->alpha = 3;
        }
    }
}
