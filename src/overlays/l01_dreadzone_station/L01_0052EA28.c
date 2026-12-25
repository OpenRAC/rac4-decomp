/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    u8 pad00[0x74];
    s32 f74;
    u8 pad78[0x1F4 - 0x78];
    void *f1F4;
} StationData;

extern StationData scripted_scene;
extern s32 D_00222B20;
extern void moby_joint_world_position(void *, s32, vu0_q *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void func_L01_0052C5F0(vu0_q, f32);
extern void func_L01_00552D98(s32 *, vu0_q, f32, f32, f32, f32, f32, s32);

/* Places the effects between the linked object's first two points and on its other two, the latter lowered a little. */
void func_L01_0052EA28(void)
{
    void *object = scripted_scene.f1F4;
    vu0_q start;
    vu0_q end;
    vu0_q left;
    vu0_q right;
    vu0_q middle;
    vu0_q lift;
    vu0_q drop;
    u64 xy;

    moby_joint_world_position(object, 0, &start);
    moby_joint_world_position(object, 1, &end);
    middle = vector_lerp(start, end, 0.5f);
    lift = vu0_pack(vu0_pair_const(0x3ECCCCCD, 0), vu0_pair_const(0xBDCCCCCD, 0));
    func_L01_0052C5F0(vu0_add_xyz(lift, middle), 1.0f);
    moby_joint_world_position(object, 2, &left);
    moby_joint_world_position(object, 3, &right);
    xy = vu0_xy_zero();
    drop = vu0_join(xy, vu0_z_const(0xBE4CCCCD));
    left = vu0_add_xyz(left, drop);
    right = vu0_add_xyz(right, drop);
    if (scripted_scene.f74 == 100) {
        func_L01_00552D98(&D_00222B20, left, 0.3f, 0.015f, 0.015f, 0.00001f, 0.6f, 120);
    }
    if (scripted_scene.f74 == 143) {
        func_L01_00552D98(&D_00222B20, right, 0.3f, 0.015f, 0.015f, 0.00001f, 0.6f, 120);
    }
}
