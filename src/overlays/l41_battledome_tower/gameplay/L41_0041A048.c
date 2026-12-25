/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u32 word[4];
} Row;

extern vu0_q D_00221440[];
vu0_q *D_00221450 = D_00221440;
extern s32 game_frame_count;
extern s32 D_002225A8;
extern vu0_q D_0022CD00[];
extern Row D_00398120[];
extern s32 func_00452D98(void *, const vu0_q *, f32, f32);
extern u32 color_mix(u32, u32, f32);
extern void func_L00_005B7820(s32 *, vu0_q *, s32, f32, s32, s32, s32);

/* Draws the glow at a point of the object, turned to the camera: a still layer in the colour of its kind and a paler one that runs through 20 steps. */
void func_L41_0041A048(u8 *moby) {
    vu0_q m[4];
    vu0_q position;
    u8 *vars = *(u8 **)(moby + 0xAC);
    f32 step;
    u32 color;
    vu0_q *facing, *across;
    s32 acc;

    if (vars == 0) {
        return;
    }
    position = vu0_turn_point(*D_00221450, (vu0_q *)(moby + 0xC0), *(vu0_q *)(moby + 0x10));
    if (func_00452D98(&D_002225A8, &position, (f32)*(s16 *)(moby + 0x32), 1.75f) == -1) {
        return;
    }
    facing = &m[2];
    m[2] = vu0_sub_xyz(position, D_0022CD00[0]);
    m[0] = D_0022CD00[4];
    m[1] = vu0_cross_acc(m[2], m[0], m[2], acc);
    *facing = vu0_resize_at_acc(facing, 0.5f, &acc);
    m[0] = vu0_scale_xyz(m[0], vu0_const_x(0x3FE00000));
    across = &m[1];
    *across = vu0_resize_at_acc(across, 1.75f, &acc);
    m[3] = position;
    func_L00_005B7820(&D_002225A8, m, 0x16, 0.0f, D_00398120[*(s16 *)(vars + 0x14)].word[2] | 0x28000000, 4, 0);
    step = (f32)(game_frame_count % 20) / 20.0f;
    color = color_mix(D_00398120[*(s16 *)(vars + 0x14)].word[2], 0x505050, 0.5f) | 0x28000000;
    func_L00_005B7820(&D_002225A8, m, 0x53, step, color, 3, 0);
}
