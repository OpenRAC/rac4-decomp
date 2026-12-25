/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct Info {
    u8 pad0[0x24];
    f32 scale;
} Info;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Info *class_info;
    u8 pad28[0x34 - 0x28];
    u16 f34;
    u8 pad36[0x70 - 0x36];
    f32 f70;
    u8 pad74[0xAC - 0x74];
    s32 *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
    u8 padF0[8];
    f32 yaw;
    u8 padFC[4];
} Moby;

extern Moby *D_00222914;
extern void moby_set_state(Moby *, u8, s32);
extern f32 angle_add(f32, f32);
extern void func_004FE1F0(vu0_q *, f32);


/* Keeps the object 17 below the one its data names and turns both with the height it was off by. */
void func_L13_004DD8C8(Moby *moby) {
    if (moby->vars != 0) {
        Moby *leader = &D_00222914[*moby->vars];
        if (leader != 0) {
            if (moby->state == 0) {
                moby->position = vu0_set_z(moby->position, vu0_float_x(vu0_lane_z(leader->position) - 17.0f));
                moby->f34 |= 0x100;
                moby_set_state(moby, 1, -1);
            } else {
                f32 height_error = vec_z(moby->position) - vu0_lane_z(leader->position) + 17.0f;
                if (height_error > 0.01f || height_error < 0.01f) {
                    moby->position = vu0_set_z(moby->position, vu0_float_x(vu0_lane_z(leader->position) - 17.0f));
                    leader->yaw = moby->yaw = angle_add(moby->yaw, height_error * 16.580627f);
                }
            }
            moby->f70 = moby->class_info->scale * 4.9f;
            func_004FE1F0(moby->basis, moby->yaw);
            moby->basis[2] = vu0_scale_xyz(moby->basis[2], vu0_const_x(0x3F28C043));
        }
    }
}
