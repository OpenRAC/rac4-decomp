/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad00[0x74];
    s32 frame;
    u8 pad78[0x1F4 - 0x78];
    Moby *moby;
    u8 pad1F8[0x204 - 0x1F8];
    void *f204;
    u8 pad208[0x20C - 0x208];
    void *f20C;
} Scene;

extern Scene scripted_scene_short[];
extern u8 D_00222C20[1];
s32 D_L01_00222A20 = 0;
extern void scene_fire_shot_from_joint(void *, s32, vu0_q, s32);
extern void flash_spawn(void *, vu0_q, vu0_q *, s32, u32, u32, f32, f32, f32);
extern void moby_ground_lightning_update(void *, void *, void *, void *, s32, s32, s32, s32);

/* Runs the effects of the scene one unit above its object, frame by frame. */
void scene_hero_animation_effects_update(void) {
    Scene *scene = scripted_scene_short;
    Moby *moby = scene->moby;
    vu0_q offset = vu0_xy_const(0, 0);
    vu0_q position, at;
    void *first, *second;

    offset = vu0_join(offset, vu0_z_const(0x3F800000));
    position = vu0_add_xyz(offset, moby->position);
    first = scene->f204;
    second = scene->f20C;
    at = position;
    if (scene->frame == 0x3AE) {
        scene_fire_shot_from_joint(first, 0, at, 0x28);
    }
    if (scene->frame == 0x3CF) {
        at = position;
        flash_spawn(moby, at, 0, -1, 0x84804030, 0x84804030, -1.5f, 1.0f, 1.25f);
    }
    if ((u32)scene->frame - 0x560 < 0x39U) {
        moby_ground_lightning_update(D_00222C20, second, &D_L01_00222A20, 0, 10, 20, 0x7F7F2000, 1);
    }
}
