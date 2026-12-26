/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"

#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 scripted_scene_short[];
s32 scene_object_last_frame = 0;
s32 scene_object_offset_switch_frame = 0;
vu0_q *scene_object_early_offset_ptr = NULL;
vu0_q *scene_object_late_offset_ptr = NULL;

/* Update the object's scale and position when the state changes. */
void scene_object_reposition_on_cue(void)
{
    u8 *state = scripted_scene_short;
    s32 value = *(s32 *)(state + 0x74);

    if (value != scene_object_last_frame) {
        u8 *object;
        vu0_q *offset;

        scene_object_last_frame = value;
        object = *(u8 **)(state + 0x1F8);
        *(f32 *)(object + 0x70) = *(f32 *)(*(u8 **)(object + 0x24) + 0x24) * 5.0f;
        if (*(s32 *)(state + 0x74) < scene_object_offset_switch_frame)
            offset = scene_object_early_offset_ptr;
        else
            offset = scene_object_late_offset_ptr;

        __asm__(
            "lqc2 $vf1, %0\n\t"
            "lqc2 $vf2, %1\n\t"
            "vadd.xyz $vf1, $vf1, $vf2\n\t"
            "sqc2 $vf1, %0"
            : "+m"(*(vu0_q *)(object + 0x10))
            : "m"(*offset)
            : "vf1", "vf2");
    }
}
