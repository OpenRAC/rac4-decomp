/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x24];
    void (*stop)(Moby *, s32);
    s32 (*start)(Moby *, Moby *, s32);
    s32 (*shots)(Moby *);
} Ops;

typedef struct {
    u8 pad0[0xE0];
    s32 fE0;
    u8 padE4[0x129 - 0xE4];
    u8 f129;
    u8 pad12A[0x160 - 0x12A];
    vu0_q f160;
    u8 pad170[4];
    f32 f174;
    f32 f178;
    s32 f17C;
    vu0_q f180;
    u8 pad190[0x1D8 - 0x190];
    Moby *f1D8;
    s32 f1DC;
    s32 f1E0;
    u8 pad1E4[0x1F0 - 0x1E4];
    u8 f1F0;
    u8 f1F1;
    u8 f1F2;
    u8 f1F3;
    s16 f1F4;
    s16 f1F6;
    s16 f1F8;
    s16 f1FA;
    s32 f1FC;
    u8 f200;
    u8 pad201[3];
    Ops *f204;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x69 - 0x21];
    u8 state_type;
    u8 pad6A[0xAC - 0x6A];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
};

typedef struct {
    vu0_q position;
    s32 f10;
} Contact;

typedef struct {
    s32 f0;
    void (*f4)(void);
} Hook;

typedef struct {
    u8 pad0[0x2EF0];
    s32 moby;
    s32 vehicle;
} Player;

typedef struct {
    u8 on;
} Flag;

extern Player *hero_pointers_pal[10];
extern u8 D_L01_003ABF40[];

extern s32 timer_tick_short(s16 *);
extern f32 math_atan2_pal(f32, f32);
extern void moby_delete_pal(Moby *);
extern Hook *class_vtable_get_pal(s32, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern Contact *moby_pvar_header_word0c(Moby *);
extern void mounted_gun_attach_gun(Moby *);
extern void mounted_gun_setup_gun(Moby *);
extern s32 mounted_gun_sync_with_gun(Moby *);
extern void mounted_gun_resume_state(Moby *);
extern void mounted_gun_idle_scan(Moby *);
extern void mounted_gun_patrol(Moby *);
extern vu0_q mounted_gun_pick_point_in_cuboid(Moby *);
extern void func_L01_00503468(Moby *);
extern s32 mounted_gun_has_line_of_fire(Moby *);
extern s32 moby_shock_update(Moby *, s32, void *);
extern s32 func_L01_005A72B8(Moby *, Contact *);
extern void moby_disable_interaction(Moby *);
extern f32 difficulty_scale_value(f32);
extern vu0_q projectile_lead_target(Moby *, s32, vu0_q, f32, f32);

/* Whether this is the first run in the current mode. */
static __inline__ s32 enter_mode(Moby *moby) {
    u8 flags = moby->fBE;

    if (!(flags & 2)) {
        moby->fBE = flags | 2;
        return 1;
    }
    return 0;
}

/* Whether this is the first run in the current state. */
static __inline__ s32 enter_state(Moby *moby) {
    u8 flags = moby->fBE;

    if ((flags ^ 1) & 1) {
        moby->fBE = flags | 1;
        return 1;
    }
    return 0;
}

/* The square of the distance on the ground. */
static __inline__ f32 flat_distance(vu0_q a, vu0_q b) {
    return vu0_stored_x(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))));
}

/* Runs a mounted gun: picks the behaviour from its mode, then lets it wander, aim at a target, fire and rest. */
void mounted_gun_update(Moby *moby) {
    Vars *vars;
    Contact *contact;
    vu0_q point;

    if (moby->state == 0) {
        mounted_gun_attach_gun(moby);
        return;
    }
    vars = moby->vars;
    if (mounted_gun_sync_with_gun(moby)) {
        Hook *hook = class_vtable_get_pal(0x20ED, 0x12, 8);

        if (hook) {
            hook->f4();
        }
        if (vars->f1D8) {
            moby_disable_interaction(vars->f1D8);
        }
        vars->f1D8 = 0;
        moby_delete_pal(moby);
        return;
    }
    contact = moby_pvar_header_word0c(vars->f1D8);
    switch (moby->state_type) {
    case 0:
        break;
    case 2:
        if (func_L01_005A72B8(vars->f1D8, contact)) {
            func_00474368(moby, 6, 3);
        }
        break;
    case 3:
        if (enter_mode(moby)) {
            vars->f1DC = 0;
            vars->f1E0 = 0;
        }
        if (!func_L01_005A72B8(vars->f1D8, contact)) {
            func_00474368(moby, 5, 2);
        } else {
            mounted_gun_patrol(moby);
            if (vars->f200 == 0 && moby->state != 10 && moby->state != 6) {
                if (flat_distance(moby->position, contact->position) < 225.0f) {
                    if (mounted_gun_has_line_of_fire(moby)) {
                        func_00474368(moby, 6, -1);
                    }
                }
            }
        }
        break;
    case 4:
        if (!moby_shock_update(vars->f1D8, 1, D_L01_003ABF40)) {
            func_00474368(moby, 4, 2);
        }
        break;
    case 1:
        if (vars->fE0) {
            vars->f204->stop(vars->f1D8, 0);
            mounted_gun_resume_state(moby);
        }
        break;
    }
    switch (moby->state) {
    case 2:
        if (vars->f204->start(vars->f1D8, moby, 1)) {
            mounted_gun_setup_gun(moby);
            if (vars->f129 == 0) {
                vars->f204->stop(vars->f1D8, 1);
                func_00474368(moby, 1, 1);
            } else {
                mounted_gun_resume_state(moby);
            }
        }
        break;
    case 4: {
        vu0_q way;
        Flag done;
        vu0_q sum[1];

        if (enter_state(moby)) {
            vars->f180 = mounted_gun_pick_point_in_cuboid(moby);
        }
        way = vu0_sub_xyz(vars->f180, moby->position);
        way = vu0_set_z(way, vu0_lit_x(0.0f));
        vars->f160 = vu0_resize_xy(&way, 0.4f);
        vars->f178 = math_atan2_pal(vec_x(way), vec_y(way));
        vars->f174 = 0;
        done.on = 0;
        sum[0] = vu0_sum_xy(vu0_square(way));
        if (vu0_stored_x(vu0_root(sum[0])) < 0.2f || vars->f1F8 > 17) {
            done.on = 1;
        }
        if (done.on) {
            func_00474368(moby, 5, -1);
        }
        break;
    }
    case 5:
        mounted_gun_idle_scan(moby);
        break;
    case 6: {
        s32 i;
        Player *player;
        vu0_q way;
        Flag ready;

        if (enter_state(moby)) {
            vars->f1F4 = 250;
        }
        if (contact->f10) {
            f32 speed = difficulty_scale_value(1.8000001f);

            point = projectile_lead_target(moby, contact->f10, vu0_pack(vu0_xy_zero(), vu0_zw_const(0)), speed, 0.0f);
        }
        for (i = 0, player = hero_pointers_pal[0]; i < 10; player = hero_pointers_pal[++i]) {
            if (player != 0 && player->moby == contact->f10 && player->vehicle == 0) {
                f32 height = collision_ground_height(point, 0, 0, 0.5f, 32.0f);

                if (0.0f < height) {
                    point = vu0_set_z(point, vu0_float_x(height + 0.1f));
                }
                break;
            }
        }
        way = vu0_sub_xyz(point, moby->position);
        vars->f178 = math_atan2_pal(vec_x(way), vec_y(way));
        {
            vu0_q sum[1];

            sum[0] = vu0_sum_xy(vu0_mul(way, way));
            vars->f174 = -math_atan2_pal(vu0_stored_x(vu0_root(sum[0])), vec_z(way));
        }
        if (moby->fBE & 4) {
            func_00474368(moby, 10, -1);
        } else {
            ready.on = 0;
            if ((timer_tick_short(&vars->f1F4) && flat_distance(moby->position, point) > 225.0f) ||
                (vars->f1F0 == 0 && !mounted_gun_has_line_of_fire(moby))) {
                ready.on = 1;
            }
            if (ready.on) {
                func_00474368(moby, 7, -1);
            }
        }
        break;
    }
    case 7:
        if (enter_state(moby)) {
            vars->f1F4 = 100;
        }
        if (timer_tick_short(&vars->f1F4)) {
            if (vars->f1F0 || mounted_gun_has_line_of_fire(moby)) {
                func_00474368(moby, 6, -1);
            } else {
                func_00474368(moby, 8, -1);
            }
        }
        break;
    case 8:
        if (enter_state(moby)) {
            vars->f1FC = 0;
        }
        func_L01_00503468(moby);
        if (vars->f204->shots(vars->f1D8) >= vars->f1F2) {
            func_00474368(moby, 9, -1);
        }
        break;
    case 9:
        if (enter_state(moby)) {
            vars->f1F4 = 50;
        }
        func_L01_00503468(moby);
        if (timer_tick_short(&vars->f1F4)) {
            if (mounted_gun_has_line_of_fire(moby)) {
                func_00474368(moby, 6, -1);
            } else {
                func_00474368(moby, 8, -1);
            }
        }
        break;
    case 10:
        if (enter_state(moby)) {
            vars->f1F4 = 100;
        }
        if (timer_tick_short(&vars->f1F4)) {
            if (vars->f1F0 || mounted_gun_has_line_of_fire(moby)) {
                func_00474368(moby, 6, -1);
            } else {
                func_00474368(moby, 8, -1);
            }
        }
        break;
    case 3:
    case 11:
        break;
    }
    moby->fBE &= 0xFB;
}
