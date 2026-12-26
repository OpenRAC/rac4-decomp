/* cflags: -mvu0-use-vf0-vf15 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x288];
    u8 damage;
    u8 pad289[0x3C7];
    vu0_q from;
    vu0_q to;
    u8 pad670[0x14];
    u8 started;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern s32 moby_line_attack(Moby *, vu0_q *, vu0_q *, s32, f32, f32, s32, s32, s32);

/* Casts the damage lines of a blade: one between two of its joints, and one of six units through two others, levelled in
 * height and swept in four steps from where it stood last time. */
void route_trooper_blade_attack(Moby *moby) {
    Vars *vars = moby->vars;
    f32 damage = vars->damage;
    vu0_q saved[2];
    vu0_q line[2];
    vu0_q span, reach, back;
    vu0_q swept[2];
    f32 z;
    s32 i;

    moby_joint_world_position(moby, 3, &line[0]);
    moby_joint_world_position(moby, 4, &line[1]);
    moby_line_attack(moby, &line[0], &line[1], 0x801, damage, 1.0f, 0, 1, 0);
    moby_joint_world_position(moby, 5, &line[0]);
    moby_joint_world_position(moby, 6, &line[1]);
    z = (vec_z(line[0]) + vec_z(line[1])) * 0.5f;
    line[0] = vu0_set_z(line[0], vu0_float_x(z));
    line[1] = vu0_set_z(line[1], vu0_float_x(z));
    span = vu0_resize_copy_in(vu0_sub_xyz(line[1], line[0]), 4.0f, saved);
    line[1] = vu0_add_xyz(line[0], span);
    reach = span;
    back = vu0_resize_copy_apart_in(reach, 2.0f, saved);
    line[0] = vu0_sub_xyz(line[0], back);
    if (vars->started) {
        for (i = 0; i < 4; i++) {
            f32 t = i * 0.25f;
            vu0_q late = vu0_float_x(t);
            vu0_q early = vu0_float_x(1.0f - t);

            swept[0] = vu0_add_xyz(vu0_scale_xyz(line[0], early), vu0_scale_xyz(vars->from, late));
            swept[1] = vu0_add_xyz(vu0_scale_xyz(line[1], early), vu0_scale_xyz(vars->to, late));
            moby_line_attack(moby, &swept[0], &swept[1], 0x801, damage, 2.0f, 0, 1, 0);
        }
    } else {
        moby_line_attack(moby, &line[0], &line[1], 0x801, damage, 2.0f, 0, 1, 0);
    }
    vars->from = line[0];
    vars->to = line[1];
    vars->started = 1;
}
