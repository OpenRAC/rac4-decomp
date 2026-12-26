/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x74];
    s32 frame;
    u8 pad78[0x1F4 - 0x78];
    void *linked_object;
} ScriptedScene;

extern ScriptedScene scripted_scene;
extern s32 D_00222C20;
extern void moby_joint_world_position_pal(void *, s32, vu0_q *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void scene_glow_spark_ring_draw(vu0_q, f32);
extern void scene_spark_box_scatter(s32 *, vu0_q, f32, f32, f32, f32, f32, s32);

/* Places the effects between the linked object's first two points and on its other two, the latter lowered a little. */
void func_L01_00530F08(void)
{
    void *object = scripted_scene.linked_object;
    vu0_q start;
    vu0_q end;
    vu0_q left;
    vu0_q right;
    vu0_q middle;
    vu0_q lift;
    vu0_q drop;
    u64 xy;

    moby_joint_world_position_pal(object, 0, &start);
    moby_joint_world_position_pal(object, 1, &end);
    middle = vector_lerp(start, end, 0.5f);
    lift = vu0_pack(vu0_pair_const(0x3ECCCCCD, 0), vu0_pair_const(0xBDCCCCCD, 0));
    scene_glow_spark_ring_draw(vu0_add_xyz(lift, middle), 1.0f);
    moby_joint_world_position_pal(object, 2, &left);
    moby_joint_world_position_pal(object, 3, &right);
    xy = vu0_xy_zero();
    drop = vu0_join(xy, vu0_z_const(0xBE4CCCCD));
    left = vu0_add_xyz(left, drop);
    right = vu0_add_xyz(right, drop);
    if (scripted_scene.frame == 83) {
        scene_spark_box_scatter(&D_00222C20, left, 0.3f, 0.015f, 0.015f, 0.00001f, 0.6f, 120);
    }
    if (scripted_scene.frame == 119) {
        scene_spark_box_scatter(&D_00222C20, right, 0.3f, 0.015f, 0.015f, 0.00001f, 0.6f, 120);
    }
}
