/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct {
    u8 pad00[0x74];
    s32 f74;
    u8 pad78[0x1F4 - 0x78];
    void *f1F4;
} StationData;

extern StationData scripted_scene;
extern s32 D_00222C20;
extern void func_0046D258(void *, s32, vu0_q *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void func_L01_0052EAB0(vu0_q, f32);
extern void func_L01_005558A8(s32 *, vu0_q, f32, f32, f32, f32, f32, s32);

/* Places the effects between the linked object's first two points and on its other two, the latter lowered a little. */
void func_L01_00530F08(void)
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

    func_0046D258(object, 0, &start);
    func_0046D258(object, 1, &end);
    middle = vector_lerp(start, end, 0.5f);
    lift = vu0_pack(vu0_pair_const(0x3ECCCCCD, 0), vu0_pair_const(0xBDCCCCCD, 0));
    func_L01_0052EAB0(vu0_add_xyz(lift, middle), 1.0f);
    func_0046D258(object, 2, &left);
    func_0046D258(object, 3, &right);
    xy = vu0_xy_zero();
    drop = vu0_join(xy, vu0_z_const(0xBE4CCCCD));
    left = vu0_add_xyz(left, drop);
    right = vu0_add_xyz(right, drop);
    if (scripted_scene.f74 == 83) {
        func_L01_005558A8(&D_00222C20, left, 0.3f, 0.015f, 0.015f, 0.00001f, 0.6f, 120);
    }
    if (scripted_scene.f74 == 119) {
        func_L01_005558A8(&D_00222C20, right, 0.3f, 0.015f, 0.015f, 0.00001f, 0.6f, 120);
    }
}
