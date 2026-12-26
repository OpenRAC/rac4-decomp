/* cflags: -G16 -mvu0-use-vf0-vf2 */
#include "common.h"

#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void func_L00_005DE048(void *, s32, void *);
extern void func_L00_0056F648(vu0_q, s32, s32, s32, s32, s32, s32, s32,
                             f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void moby_ground_lightning_update(void *, s32, void *, s32, s32, s32, s32, s32);
extern void effect_spawn_spark_burst(void *, vu0_q, vu0_q, s32, f32, f32, f32,
                             s32, s32, s32, s32);

extern u8 scripted_scene_short[];
extern u8 D_222B20[1];
extern u8 scene_linked_object_lightning_state[1];
extern vu0_q D_222B50[1];
vu0_q *scene_spark_velocity_ptr_short = 0;

/* Dispatch effects using the current state and a position from the active object. */
void func_L01_0052E7E0(void)
{
    u8 *state = scripted_scene_short;
    s32 object = *(s32 *)(state + 0x1F4);
    vu0_q position;

    func_L00_005DE048(*(void **)(state + 0x1F8), 0, &position);
    if (*(s32 *)(state + 0x74) == 0x7D6) {
        func_L00_0056F648(position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2,
                          0.5f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7,
                          0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF,
                          0x3064FF, 0, 0, 0, D_222B50[0]);
    }
    if ((u32)(*(s32 *)(state + 0x74) - 0x493) < 0x8B)
        moby_ground_lightning_update(D_222B20, object, scene_linked_object_lightning_state, 0, 0x78, 0x78, 0x7F7F2000, 1);
    if (*(s32 *)(state + 0x74) == 0x824)
        effect_spawn_spark_burst(D_222B20, position, *scene_spark_velocity_ptr_short, 0xA, 0.05f, 0.016666668f, 0.0f,
                          0xF, 0x1E, 0x40003CFF, 0);
    if (*(s32 *)(state + 0x74) == 0x82A) {
        vu0_q direction = *scene_spark_velocity_ptr_short;

        __asm__("vsub.xyz %0, $vf0, %0" : "+j"(direction));
        effect_spawn_spark_burst(D_222B20, position, direction, 5, 0.05f, 0.0016666668234393f, 0.0f,
                          0xF, 0x1E, 0x40003CFF, 0);
    }
}
