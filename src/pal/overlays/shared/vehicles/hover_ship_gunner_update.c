/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*get_view_index)(Hero *);
} HeroMethods;

typedef struct {
    u8 pad0[0x100];
    f32 f100;
    f32 f104;
    f32 f108;
    f32 f10C;
    u8 pad110[0x90];
    s32 buttons;
} Pad;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0x3BA - 0x18];
    s16 input_lock_timer;
    u8 pad3BC[0x266D - 0x3BC];
    u8 is_local;
    u8 pad266E[0x2EFC - 0x266E];
    vu0_q *view_camera;
    Pad *f2F00;
};

typedef struct {
    u8 pad0[0x2BC];
    Hero *passenger;
    u8 pad2C0[0x2DF - 0x2C0];
    u8 f2DF;
    u8 pad2E0[8];
    f32 health;
} Vehicle;

typedef struct {
    u8 pad0[0x170];
    Vehicle *vehicle;
    u8 pad174[0x1F6 - 0x174];
    u8 loaded_count;
    u8 load_frames;
    u8 f1F8;
    u8 f1F9;
    u8 f1FA;
    u8 pad1FB[0x230 - 0x1FB];
    s32 lock_targets[12];
    s32 f260;
    u8 camera_index;
    u8 f265;
    u8 lock_delay;
    u8 f267;
    u8 f268;
    u8 pad269[7];
    f32 aim_yaw;
    f32 aim_pitch;
    f32 f278;
    f32 f27C;
    vu0_q camera_offset;
    vu0_q camera_angles;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x67 - 0x20];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    Vars *pvars;
    u8 padB0[0x10];
    vu0_q basis[3];
    vu0_q fF0;
};

extern vu0_q hover_ship_gunner_offsets[];
vu0_q *hover_ship_gunner_offsets_ptr = hover_ship_gunner_offsets;
s32 D_L05_0022187C = 1;
extern s32 D_L05_00221878;
extern s32 D_L05_00222ABC;
extern s32 D_L05_00222AC4;
extern s32 D_L05_00222AC8;
extern s32 D_00223220[2];
extern s32 is_multiplayer;
extern u8 *match_rules;
extern void hover_ship_gun_clear_targets(Moby *, Vars *);
extern void camera_scripted_start(s32, vu0_q, vu0_q *, s32, s32, s32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern void vehicle_gun_prune_targets(Moby *, Vars *, vu0_q);
extern Pad *vehicle_turret_aim_from_pad(Moby *, Vars *, Hero *, f32 *, f32 *, f32 *, f32 *);
extern void vehicle_gun_camera_update(Moby *, Vars *);
extern s32 hover_ship_gun_find_target(Moby *, Vars *, vu0_q, Hero *, s32, s32);
extern vu0_q lock_on_draw_marks(Moby *, Vars *, Hero *, vu0_q, s32 *, s32, s32);
extern s32 timer_tick_byte(u8 *);
extern s32 lock_on_take_target(Moby *, Vars *, vu0_q *);
extern s32 shot_net_note_fired(Hero *, s32, u8, s32, vu0_q *, s32);

/* Runs the gun of a vehicle's second seat: the local gunner turns it, marks targets and fires at them; without one it rests. */
void hover_ship_gunner_update(Moby *moby) {
    vu0_q place;
    Vars *vars = moby->pvars;
    Vehicle *vehicle = vars->vehicle;
    Hero *hero = vehicle->passenger;

    if (hero->is_local != 0) {
        if (D_L05_00222ABC != 0) {
            if (D_L05_00221878 != 0) {
                D_L05_00222AC8 = 2;
            } else if (D_L05_0022187C != 0) {
                D_L05_00222AC8 = 2;
                D_L05_00222AC4 = 2;
            } else {
                D_L05_00222AC8 = 0;
            }
        }
        if (vars->camera_index == 0x40 || vars->camera_index == 0x7F) {
            vars->aim_yaw = ((f32 *)&moby->fF0)[2];
            vars->aim_pitch = 0.0f;
            vars->f278 = 0.0f;
            vars->f27C = 0.0f;
            vars->f267 = 0;
            vars->f268 = 0;
            vars->f265 = 0;
            vars->f1FA = 0;
            vars->lock_delay = 3;
            hover_ship_gun_clear_targets(moby, vars);
            vars->camera_index = hero->methods->get_view_index(hero);
            camera_scripted_start(hero->methods->get_view_index(hero), hero->view_camera[0], &hero->view_camera[1], 1, 0, 0);
            vars->camera_offset = vu0_sub_xyz(hero->view_camera[0], moby->position);
            vars->camera_angles = hero->view_camera[1];
        } else {
            s32 fire = 0;
            vu0_q facing = vector_from_angles_pal(D_00223220, 1.0f, vars->aim_yaw, -vars->aim_pitch);
            Pad *pad;

            vehicle_gun_prune_targets(moby, vars, facing);
            pad = vehicle_turret_aim_from_pad(moby, vars, hero, &vars->aim_yaw, &vars->f278, &vars->aim_pitch, &vars->f27C);
            if (hero->input_lock_timer == 0) {
                if (pad->buttons & 0x28) {
                    fire = 1;
                }
            } else {
                vars->f1FA = 0;
            }
            vehicle_gun_camera_update(moby, vars);
            if (vehicle->health > 0.0f) {
                s32 found = hover_ship_gun_find_target(moby, vars, facing, hero, fire, 0);

                place = lock_on_draw_marks(moby, vars, hero, facing, &vars->f260, found, 0);
                timer_tick_byte(&vars->f268);
                if (timer_tick_byte(&vars->load_frames) && vars->loaded_count < 6) {
                    vars->load_frames = 50;
                    vars->loaded_count++;
                }
                if (vars->loaded_count != 0) {
                    s32 count = vars->f1F9 + 1;

                    if (count > 10) {
                        count = 10;
                    }
                    vars->f1F9 = count;
                } else {
                    vars->f1F9 = 0;
                }
                if (!fire && vars->f268 == 0 && vars->loaded_count != 0 && vars->f1F9 >= 3) {
                    s32 target = lock_on_take_target(moby, vars, &place);

                    if (target != 0 || (vars->f1FA != 0 && vars->lock_delay == 0)) {
                        if (is_multiplayer == 1 && match_rules != 0 && match_rules[0x20] == 0) {
                            vars->loaded_count--;
                        }
                        vars->load_frames = 50;
                        shot_net_note_fired(hero, 10, vehicle->f2DF, target, &place, 0);
                        vehicle->f2DF = (vehicle->f2DF + 1) % 6;
                        vars->f268 = 7;
                        vars->lock_delay = 12;
                        vars->f267 = 12;
                    }
                }
            }
            vars->f1FA = fire;
        }
    } else if (vars->camera_index == 0x40) {
        s32 count = is_multiplayer == 1 ? 6 : 12;
        s32 i;

        vars->lock_delay = 0;
        vars->f267 = 0;
        vars->f268 = 0;
        vars->f265 = 0;
        vars->f1FA = 0;
        for (i = 0; i < count; i++) {
            vars->lock_targets[i] = 0;
        }
        vars->camera_index = 0x7F;
        vars->camera_offset = vu0_turn(hover_ship_gunner_offsets_ptr[1], moby->basis);
        vars->camera_angles = moby->fF0;
    } else if (vars->camera_index != 0x7F && moby->f67 == 9) {
        Pad *pad = hero->f2F00;

        pad->f108 = 0.0f;
        pad->f10C = 0.0f;
        pad->f100 = 0.0f;
        pad->f104 = 0.0f;
    }
}
