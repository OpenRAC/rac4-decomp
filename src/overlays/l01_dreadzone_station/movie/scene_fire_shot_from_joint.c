/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 p0[0x74];
    s32 frame;
} ScriptedScene;

extern ScriptedScene scripted_scene;

extern void moby_joint_world_position(void *, s32, vu0_q *);
extern void *shot_spawn(vu0_q *, vu0_q *, void *, s32, s32 *, s32, f32, f32, u32);
extern void shot_set_kind(void *, s32);
extern void shot_set_life(void *, s32);
extern void flash_spawn(void *, vu0_q, s32, s32, u32, u32, f32, f32, f32);

/* Fires a shot from one of an object's joints at a point, with a flash of light where it leaves. */
void scene_fire_shot_from_joint(void *object, s32 joint, vu0_q target, s32 owner) {
    vu0_q position, step;
    s32 color;
    void *shot;

    moby_joint_world_position(object, joint, &position);
    if (scripted_scene.frame == 0x1B1) {
        vu0_q xy = vu0_xy_const(0xC0000000, 0x41700000);
        vu0_q zw = vu0_z_const(0);

        position = vu0_add_xyz(position, vu0_join(xy, zw));
    }
    step = vu0_sub_xyz(target, position);
    step = vu0_resize_at(&step, 0.35f);
    color = 0x80000000;
    shot = shot_spawn(&position, &step, object, 1, &color, -1, 1.6f, 0.0f, 0xFFFFFFFF);
    if (shot != 0) {
        /* The disc compares the level and calls the same thing either way ("beq $v1, $a0" at 0x52FD9C). */
        if (scripted_scene.frame != 0x62C) {
            shot_set_kind(shot, 6);
        } else {
            shot_set_kind(shot, 6);
        }
        shot_set_life(shot, owner);
        flash_spawn(object, position, 0, -1, 0x84304080, 0x84304080, 0.5f, 1.0f, 1.25f);
    }
}
