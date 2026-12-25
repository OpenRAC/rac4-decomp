/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Vars Vars;

typedef struct {
    u8 pad00[0x10];
    s32 f10;
    u8 pad14[0x24 - 0x14];
    f32 scale;
} Model;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Model *model;
    u8 pad28[0x34 - 0x28];
    u16 f34;
    u8 pad36[0x54 - 0x36];
    u8 clip;
    u8 f55;
    u8 pad56[0x67 - 0x56];
    u8 step;
    u8 pad68[0x70 - 0x68];
    f32 scale;
    u8 pad74[0x98 - 0x74];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 flags;
    u8 padBF[0xF8 - 0xBF];
    f32 yaw;
} Moby;

struct Vars {
    u8 pad000[0x60];
    Moby *target;
    u8 pad064[0xF8 - 0x64];
    u8 fF8;
    u8 pad0F9[0x288 - 0xF9];
    s32 f288;
    s32 f28C;
    u8 f290;
    u8 pad291[3];
    s32 f294;
    f32 f298;
    f32 speed;
    f32 f2A0;
    f32 f2A4;
    s32 f2A8;
    s32 f2AC;
    s32 f2B0;
    s32 f2B4;
    f32 heading;
    f32 turn;
    Moby *child;
    u8 shots;
    u8 barrel;
    u8 seen;
    u8 pad2C7[0x2E0 - 0x2C7];
    vu0_q look;
    u8 pad2F0[0x354 - 0x2F0];
    f32 pitch;
};

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    vu0_q rotation;
} Player;

typedef struct {
    vu0_q q;
} Vector;

extern s32 func_L01_004BB890(Moby *);
extern s32 func_L01_004BBDE0(Moby *);
extern void func_L01_004BBAE0(Moby *);
extern void func_L01_004BBB80(Moby *);
extern void func_L01_004BBFC0(Moby *, s32);
extern void func_L01_004BC030(Moby *);
extern void func_L01_00591C70(Moby *, s32);
extern s32 func_L01_00626740(s32, Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void sound_stop_by_index(s32, Moby *);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern s32 timer_tick(s32 *);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern f32 angle_approach_accel(f32 *, f32, f32 *, f32, f32, f32, s32);
extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern void *shot_1b1e_spawn(void *, vu0_q *, vu0_q *, s32, s32, f32, f32, void *, s32, s32, f32);
extern void hero_teleport(Player *, void *, void *, s32, s32, s32, s32, s32);

extern s32 current_level;
extern s32 current_mission;
extern Player *hero_pointers[];

/* 1 the first time it is asked in a state. */
static __inline__ s32 state_begins(Moby *moby) {
    if ((moby->flags ^ 1) & 1) {
        moby->flags |= 1;
        return 1;
    }
    return 0;
}

/* 1 the first time it is asked in a step of the gun. */
static __inline__ s32 step_begins(Moby *moby) {
    if (!(moby->flags & 0x20)) {
        moby->flags |= 0x20;
        return 1;
    }
    return 0;
}

/* The distance between two points, seen from above. */
static __inline__ f32 distance_xy(vu0_q b, vu0_q a) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(a, b);
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(way, way), vu0_ones(), acc), saved));
}

/* The heading from one point to another. */
static __inline__ f32 heading_to(vu0_q to, vu0_q from) {
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* The size of the object against its model's own. */
static __inline__ f32 size_of(Moby *moby) {
    return moby->scale / moby->model->scale;
}

/* Gives the object a size against its model's own. */
static __inline__ void set_size(Moby *moby, f32 size) {
    moby->scale = moby->model->scale * size;
}


/* Update of a turret that comes out of the ground: watches, turns to its target, fires in turn from its barrels and folds up.
 * to is read before it is set, as on the disc (lqc2 from 0x60(sp)): only its w is left. */
void func_L01_004BAC20(Moby *moby) {
    Vars *vars = moby->vars;
    s32 active;
    s32 i;
    Player *player;

    if (func_L01_004BB890(moby)) {
        return;
    }
    if (func_L01_004BBDE0(moby)) {
        return;
    }
    active = 1;
    switch (moby->state) {
    case 1:
    case 8:
        if (state_begins(moby)) {
            vars->f2B0 = rand_int(15, 60);
        }
        if (moby->step != 0 && moby->step != 6) {
            func_L01_00591C70(moby, 6);
        }
        if (vars->seen && timer_tick(&vars->f2B0) && moby->step == 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2:
        if (state_begins(moby)) {
            vars->f2B0 = rand_int(15, 60);
            vars->f2AC = rand_int(300, 600);
            vars->f2A8 = rand_int(60, 120);
            vars->heading = moby->yaw;
        }
        if (moby->step == 0) {
            func_L01_00591C70(moby, 1);
        }
        if (moby->step == 2) {
            angle_approach_accel(&moby->yaw, vars->heading, &vars->turn, 0.00698131742f, 0.00349065871f, 0.157079637f, 0);
            if (timer_tick(&vars->f2A8)) {
                vars->f2A8 = rand_int(60, 120);
                vars->heading = rand_angle();
            }
            if (timer_tick(&vars->f2AC)) {
                moby_set_state(moby, 1, -1);
            }
            if (timer_tick(&vars->f2B0) && vars->seen) {
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        if (state_begins(moby)) {
            vars->f2AC = rand_int(300, 600);
        }
        active = 0;
        if (moby->step == 0) {
            func_L01_00591C70(moby, 1);
        }
        if (!vars->seen) {
            if (timer_tick(&vars->f2AC) && moby->step == 2) {
                moby_set_state(moby, 2, -1);
                break;
            }
        } else {
            vars->f2AC = rand_int(5, 15);
        }
        if (moby->step >= 2 && moby->step <= 4) {
            angle_approach_accel(&moby->yaw, heading_to(vars->look, moby->position), &vars->turn, 0.00698131742f, 0.00349065871f,
                          0.157079637f, 0);
            vars->pitch = -math_atan2(distance_xy(vars->look, moby->position), vu0_lane_z(vars->look) - vu0_lane_z(moby->position));
            if (moby->step == 2 && angle_distance(moby->yaw, heading_to(vars->look, moby->position)) < 0.052359879f) {
                func_L01_00591C70(moby, 3);
            }
        }
        break;
    case 5:
        if (state_begins(moby)) {
            func_L01_004BBAE0(moby);
            moby_set_state(moby, 5, -1);
            state_begins(moby);
            if (vars->child != 0) {
                set_size(moby, 0.0f);
            }
        }
        if (vars->child != 0) {
            moby->scale = moby->model->scale * (moby->scale / moby->model->scale) + 0.01f;
            if (size_of(moby) >= size_of(vars->child)) {
                set_size(moby, size_of(vars->child));
                moby_set_state(moby, 1, -1);
            }
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 4:
        if (state_begins(moby)) {
            func_L01_004BBB80(moby);
        }
        break;
    case 6:
    case 7:
    case 9:
        break;
    }
    if (vars->turn > 0.00290888222f && !func_L01_00626740(1, moby)) {
        sound_play_moby(1, 4, moby);
    } else if (vars->turn <= 0.00290888222f) {
        sound_stop_by_index(1, moby);
    }
    if (moby->state != 4 && moby->state < 7) {
        switch (moby->step) {
        case 0:
            if (moby->clip != 0) {
                moby_set_anim(moby, 0, 0, 0.0f);
                moby->f55 &= ~0x10;
                moby->f34 &= ~0x1000;
            }
            moby->f98 = 0;
            break;
        case 1:
            if (!func_L01_00626740(0, moby)) {
                sound_play_moby(0, 4, moby);
            }
            if (moby->clip != 1) {
                moby_set_anim(moby, 1, 0, 0.0f);
                moby->f55 |= 0x10;
                moby->f34 &= ~0x1000;
            }
            moby->f98 = 0;
            if (moby->f55 & 2) {
                for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                    if (player != 0) {
                        vu0_q middle = moby->position;
                        f32 reach, far;
                        s32 inside;

                        middle = vu0_add_z(middle, vu0_float_x(moby->scale / moby->model->scale * 0.5f));
                        far = distance(middle, player->position);
                        reach = size_of(moby) * 0.05f;
                        inside = far < reach;
                        if ((u8)inside) {
                            f32 pair[2];
                            Vector to;
                            s32 vf15;
                            f32 angle = rand_angle();

                            vu0_sin_cos(angle, pair, vf15);
                            to.q = vu0_set_xyz(to.q, vu0_join(vu0_quad_floats(pair[1] * reach, pair[0] * reach), vu0_pair_const(0, 0)));
                            to.q = vu0_add_xyz(to.q, player->position);
                            hero_teleport(player, &to.q, &player->rotation, -1, 1, 1, 0, 1);
                        }
                    }
                }
                sound_stop_by_index(0, moby);
                func_L01_00591C70(moby, 2);
            }
            break;
        case 2:
            if (moby->clip != 2) {
                moby_set_anim(moby, 2, 0, 0.0f);
                moby->f55 &= ~0x10;
                moby->f34 |= 0x1000;
            }
            moby->f98 = moby->model->f10;
            break;
        case 3:
            if (step_begins(moby)) {
                vars->f2B4 = vars->f28C;
            }
            if (moby->clip != 2) {
                moby_set_anim(moby, 2, 0, 0.0f);
                moby->f55 &= ~0x10;
                moby->f34 |= 0x1000;
            }
            moby->f98 = moby->model->f10;
            if (timer_tick(&vars->f2B4)) {
                func_L01_00591C70(moby, 4);
            }
            break;
        case 4:
            if (step_begins(moby)) {
                vars->shots = vars->f290;
                moby->f34 |= 0x1000;
            }
            if (moby->clip != 3 && timer_tick(&vars->f294)) {
                vu0_q rows[4];
                vu0_q at;
                vu0_q way;

                if (moby->clip != 3) {
                    moby_set_anim(moby, 3, 0, 0.0f);
                }
                moby->f55 &= ~0x10;
                vars->f2B4 = vars->f294;
                moby_joint_world_position(moby, vars->barrel, &at);
                moby_joint_world_matrix(moby, vars->barrel, rows);
                way = vu0_scale_xyz(rows[0], vu0_float_x(vars->speed * 0.0166666675f));
                vars->barrel++;
                if (vars->barrel >= 4) {
                    vars->barrel = 0;
                }
                vars->shots--;
                shot_1b1e_spawn(moby, &at, &way, vars->fF8, 0x808080, vars->f2A0, vars->f298 * 0.104719765f, vars->target,
                                  (current_level == 5 || current_level == 25) && current_mission == 8 ? 180 : 90, 10, 1.0f);
                sound_play_moby(2, 0, moby);
            } else if (moby->f55 & 2) {
                if (moby->clip != 2) {
                    moby_set_anim(moby, 2, 0, 0.0f);
                }
            }
            moby->f98 = moby->model->f10;
            if (vars->shots == 0) {
                func_L01_00591C70(moby, 5);
            }
            break;
        case 5:
            if (step_begins(moby)) {
                vars->f2B4 = vars->f288;
                moby->f34 |= 0x1000;
            }
            if (moby->clip != 2) {
                moby_set_anim(moby, 2, 0, 0.0f);
                moby->f55 &= ~0x10;
            }
            moby->f98 = moby->model->f10;
            if (timer_tick(&vars->f2B4)) {
                func_L01_00591C70(moby, 2);
            }
            break;
        case 6:
            if (!func_L01_00626740(0, moby)) {
                sound_play_moby(0, 4, moby);
            }
            angle_approach_accel(&moby->yaw, vars->f2A4, &vars->turn, 0.00698131742f, 0.00349065871f, 0.157079637f, 0);
            if (angle_distance(moby->yaw, vars->f2A4) < 0.052359879f) {
                if (moby->clip != 4) {
                    moby_set_anim(moby, 4, 0, 0.0f);
                    moby->f55 |= 0x10;
                    moby->f34 &= ~0x1000;
                }
                moby->f98 = 0;
                if (moby->f55 & 2) {
                    sound_stop_by_index(0, moby);
                    func_L01_00591C70(moby, 0);
                }
            }
            break;
        }
    }
    func_L01_004BBFC0(moby, active);
    func_L01_004BC030(moby);
}
