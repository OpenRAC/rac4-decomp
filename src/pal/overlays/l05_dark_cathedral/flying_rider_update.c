/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 p0[0x83];
    u8 f83;
    u8 p84[0x3C0 - 0x84];
    s32 f3C0;
    u8 p3C4[0x450 - 0x3C4];
    Moby *rider;
    f32 f454;
    f32 f458;
    f32 f45C;
    u8 p460[0x46C - 0x460];
    s16 timer;
    s16 shots_left;
} FlyingRiderVars;

struct Moby {
    u8 p0[0x10];
    vu0_q pos;
    u8 state;
    u8 p21[0x32 - 0x21];
    s16 f32;
    u8 p34[0x68 - 0x34];
    u8 previous_state;
    u8 mode;
    u16 state_timer;
    u8 p6C[0xAC - 0x6C];
    FlyingRiderVars *vars;
    u8 pB0[0xBE - 0xB0];
    u8 entered;
    u8 pBF[0xF8 - 0xBF];
    f32 yaw;
};

extern s32 zero_vector[2];
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 timer_tick_short(s16 *);
extern void moby_set_anim(void *, s32, s32, f32);
extern void func_00474368(void *, s32, s32);
extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern s32 encounter_request_reinforcement(s32, void *, s32);
extern s32 encounter_refund_reinforcement(void *);
extern void moby_motion_move(Moby *, vu0_q, f32);
extern void flying_rider_init(Moby *);
extern void func_L05_004F3F58(Moby *);
extern void flying_rider_update_gun(Moby *);
extern void flying_rider_destroy(Moby *);
extern void flying_rider_move_to_offset(Moby *);
extern void flying_rider_approach_angles(Moby *);
extern vu0_q flying_rider_get_offset_point(Moby *, f32, f32, f32);
extern void flying_rider_pick_formation_slot(Moby *);
extern void flying_rider_fire_shot(Moby *);
extern s32 flying_rider_check_target(Moby *);
extern void flying_rider_draw_charge_glow(Moby *);

/* True the first time it is asked in a state. */
static __inline__ s32 entered(Moby *moby) {
    if ((moby->entered ^ 1) & 1) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q v = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* Joins two halves of a vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* A point two units above another. */
static __inline__ vu0_q above(vu0_q v) {
    v = vu0_add_z(v, vu0_const_x(0x40000000));
    return vu0_set_w(v, vu0_w_const(0x3F80));
}

/* Updates the flying rider: its approach to the path and its shots, then its death fall and explosion. */
void flying_rider_update(Moby *moby) {
    FlyingRiderVars *vars;

    if (moby->mode == 0) {
        flying_rider_init(moby);
    }
    func_L05_004F3F58(moby);
    vars = moby->vars;
    switch (moby->mode) {
    case 1:
        if (flying_rider_check_target(moby)) {
            func_00474368(moby, 2, 2);
        }
        break;
    case 2:
        if (entered(moby)) {
            flying_rider_pick_formation_slot(moby);
            vars->timer = distance(flying_rider_get_offset_point(moby, vars->f454, vars->f458, vars->f45C), moby->pos) / 0.16000001f;
        }
        if (flying_rider_check_target(moby)) {
            flying_rider_approach_angles(moby);
            if (timer_tick_short(&vars->timer)) {
                func_00474368(moby, 3, 3);
            }
        } else {
            func_00474368(moby, 1, 1);
        }
        break;
    case 3:
        if (!flying_rider_check_target(moby)) {
            func_00474368(moby, 1, 1);
        } else {
            flying_rider_move_to_offset(moby);
        }
        break;
    case 4:
    case 5:
        break;
    }
    switch (moby->state) {
    case 1:
    case 2:
        break;
    case 3:
        if (camera_test_sphere(above(moby->pos), moby->f32, 0) >= 0 && encounter_request_reinforcement(vars->f3C0, moby, 0)) {
            moby_set_anim(vars->rider, 1, 8, 0.0f);
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        if (entered(moby)) {
            vars->timer = 100;
        }
        flying_rider_draw_charge_glow(moby);
        if (timer_tick_short(&vars->timer)) {
            moby_set_anim(vars->rider, 2, 8, 0.0f);
            func_00474368(moby, 5, -1);
        }
        break;
    case 5:
        if (entered(moby)) {
            vars->timer = 5;
            if (moby->previous_state != 5) {
                vars->shots_left = 10;
            }
        }
        if (timer_tick_short(&vars->timer)) {
            timer_tick_short(&vars->shots_left);
            flying_rider_fire_shot(moby);
            if (vars->shots_left == 0) {
                encounter_refund_reinforcement(moby);
                moby_set_anim(vars->rider, 0, 8, 0.0f);
                func_00474368(moby, 2, 2);
            } else {
                func_00474368(moby, 5, -1);
            }
        }
        break;
    case 6:
        if (entered(moby)) {
            flying_rider_destroy(moby);
        }
        break;
    case 7:
        break;
    case 8:
        vars->f83 = 1;
        moby_motion_move(moby, join(vu0_xy_const(0, 0), vu0_z_const(0x3E23D70B)), moby->yaw);
        vars->f83 = 0;
        if (moby->state_timer > 150) {
            explosion_spawn(vars->rider->pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0,
                          0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF,
                          0x3064FF, 0, 0, 0, *(vu0_q *)zero_vector);
            flying_rider_destroy(moby);
        }
        break;
    }
    flying_rider_update_gun(moby);
}
