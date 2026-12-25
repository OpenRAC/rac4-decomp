/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *f1C;
} Sound;

typedef struct {
    u8 pad000[0x50];
    u8 f50[0x80];
    u8 padD0[0x60];
    vu0_q target;
    u8 pad140[0x78];
    f32 f1B8;
    u8 pad1BC[0x7C];
    f32 f238;
    u8 pad23C[0x14];
    f32 turnSpeed;
    f32 pitchSpeed;
    u8 pad258[8];
    f32 pitch;
    u8 pad264[0x10];
    s32 sound;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    Vars *vars;
    u8 padB0[0x40];
    f32 angle[4];
};

extern f32 math_atan2(f32, f32);
extern f32 angle_approach_accel(f32 *, f32 *, s32, f32, f32, f32, f32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void func_004DFF28(s32 *, Moby *, s32);
extern Sound *sound_from_handle(s16);
extern void sound_stop_handle(s32);
extern void func_L01_00599C28(void *, vu0_q, vu0_q *, vu0_q *);
extern s32 zero_vector[2];

static __inline__ f32 heading(vu0_q from, vu0_q to) {
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Turns the moby towards its target in both angles, keeps its motor sound going while it turns and moves its joints. */
void func_L05_004DFD60(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q before[1];
    vu0_q left;
    vu0_q right;
    vu0_q way;
    Sound *sound;
    f32 angle;

    before[0] = *(vu0_q *)moby->angle;
    angle = heading(moby->position, vars->target);
    angle_approach_accel(&moby->angle[2], &vars->turnSpeed, 0, angle, 0.0023271057f, 0.0034906587f, 0.20943953f);
    moby_joint_world_position(moby, 0, &left);
    moby_joint_world_position(moby, 1, &right);
    way = vu0_sub_xyz(vu0_lerp_xyz(left, right, vu0_const_x(0x3F000000)), vars->target);
    angle = math_atan2(length_xy(way), vec_z(way));
    angle_approach_accel(&vars->pitch, &vars->pitchSpeed, 0, angle, 0.0023271057f, 0.0034906587f, 0.20943953f);
    vars->f1B8 = vars->pitch;
    vars->f238 = vars->pitch;
    if (moby->state == 3) {
        func_004DFF28(&vars->sound, moby, 3);
    } else if (fabsf(vars->turnSpeed) > 0.0f) {
        func_004DFF28(&vars->sound, moby, 4);
    } else {
        sound = sound_from_handle(vars->sound);
        if (sound != 0 && moby == sound->f1C && sound->f10 != 0) {
            sound_stop_handle(vars->sound);
            vars->sound = -1;
        }
    }
    func_L01_00599C28(vars->f50, *(vu0_q *)&zero_vector, before, (vu0_q *)moby->angle);
}
