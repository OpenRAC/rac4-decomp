/* cflags: -O2 -G16 -fopt-stack -mvu0-use-vf0-vf3 -ffast-math */
#include "vu0.h"
#include "pal/effect_0041B550.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Arena {
    u8 pad00[0x74];
    s32 frame;
    u8 pad78[0x1F4 - 0x78];
    void *owner;
    void *object;
} Arena;

extern Arena scripted_scene;
/* Only the base addresses of the context and its byte flag are passed here. */
extern u8 D_00222C20[1];
extern u8 scene_linked_object_lightning_state[1];
extern PalEffectQuad D_00222C50;
extern vu0_q D_L01_0021E350;
vu0_q *D_L01_0021E360 = &D_L01_0021E350;

extern void moby_joint_world_position_pal(void *, s32, vu0_q *);
extern void moby_ground_lightning_update(void *, void *, void *, void *, s32, s32, s32, s32);
extern void effect_spawn_spark_burst(u8 *, vu0_q, vu0_q, f32, f32, f32, s32, s32, s32, s32, s32);

/* The last two cues use opposite directions from the same local vector. */
void func_L01_00530CC0(void)
{
    vu0_q pos;
    void *owner = scripted_scene.owner;

    moby_joint_world_position_pal(scripted_scene.object, 0, &pos);
    if (scripted_scene.frame == 0x688)
        explosion_spawn(pos, PAL_COLORED_EFFECT_ARGS(0.5f), D_00222C50);

    if ((u32)scripted_scene.frame - 0x3D0 < 0x74U)
        moby_ground_lightning_update(D_00222C20, owner, scene_linked_object_lightning_state, NULL, 100, 100, 0x7F7F2000, 1);

    if (scripted_scene.frame == 0x6C9)
        effect_spawn_spark_burst(D_00222C20, pos, *D_L01_0021E360,
                          0.05f, 0.0200000014f, 0.0f, 10, 12, 25, 0x40003CFF, 0);
    if (scripted_scene.frame == 0x6CE)
        effect_spawn_spark_burst(D_00222C20, pos, vu0_neg_xyz(*D_L01_0021E360),
                          0.05f, 0.002f, 0.0f, 5, 12, 25, 0x40003CFF, 0);
}
