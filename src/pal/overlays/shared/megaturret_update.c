/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    s32 collision;
    u8 pad14[0x24 - 0x14];
    f32 scale;
} Class;

typedef struct MegaTurretVars MegaTurretVars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x23 - 0x21];
    u8 alpha;
    Class *class;
    u8 pad28[0x34 - 0x28];
    u16 flags;
    u8 pad36[0x48 - 0x36];
    f32 anim_speed;
    u8 pad4C[0x70 - 0x4C];
    f32 scale;
    u8 pad74[0x98 - 0x74];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    MegaTurretVars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[0xF0 - 0xBE];
    u8 fF0[0x10];
} Moby;

typedef struct {
    u8 pad0000[0x25CC];
    s32 state;
    u8 pad25D0[0x2F10 - 0x25D0];
    s32 player_index;
} Hero;

struct MegaTurretVars {
    vu0_q velocity;
    vu0_q f10;
    vu0_q f20;
    vu0_q f30;
    s32 f40;
    s32 f44;
    s32 f48;
    s16 f4C;
    s8 slot;
    s8 trail;
    s32 f50;
    u8 pad54[0x5C - 0x54];
    s32 f5C;
    u8 pad60[0x64 - 0x60];
    s32 f64;
    u8 pad68[0x70 - 0x68];
    Moby *attached;
    f32 f74[3];
    u8 f80[0x10];
    s16 f90;
    u8 pad92[0x9C - 0x92];
    s16 f9C;
    s16 f9E;
    Hero *owner;
    s32 fA4;
};

typedef struct {
    vu0_q start;
    vu0_q end;
    vu0_q velocity;
    Moby *moby;
    s32 *options;
    s32 mode;
    f32 radius;
    f32 f40;
    f32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 material;
    s32 f58;
    f32 f5C;
} ProjectileSweep;

typedef struct {
    s32 owners[64];
    s32 active[64];
} Table;

extern Table D_357D68;
extern f32 D_L01_0022199C;
f32 D_L01_002219B4 = 0.45f;
extern s32 water_areas[2];
extern s32 D_L01_002238D8[2];
extern u8 draw_callbacks[4];
extern Moby *water_ripple_spawn(vu0_q *, s32, s32, f32, f32);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern s32 timer_tick_pal(s32 *);
extern s32 timer_tick_seconds(s32 *);
extern void moby_delete_pal(Moby *);
extern f32 moby_compute_anim_time(Moby *);
extern void moby_set_anim_flags(Moby *, s32, s32, s32, f32);
extern void func_00474368(Moby *, s32, s32);
extern void explosion_small_spawn(Moby *, vu0_q, s32, f32, f32);
extern s32 sound_play_class_on_moby_pal(s32, s32, Moby *, s32);
extern void water_disturb_surface(s32, s32, s32, f32, f32, f32, f32);
extern void projectile_offset_down(vu0_q *, vu0_q *, f32);
extern s32 projectile_path_alloc(Moby *, vu0_q *, Hero *, f32, f32, f32);
extern void projectile_path_release(s32);
extern void projectile_path_follow_ground(s32, vu0_q *, vu0_q *, Hero *);
extern void object_set_random_heading(Moby *);
extern void weapon9_lob_list_keep_nearest_per_frame(Hero *);
extern void moby_settle_on_ground(Moby *);
extern void weapon9_lob_move(Moby *);
extern void megaturret_spawn_sink_particle(Moby *);
extern void megaturret_joint_collision_check(Moby *);
extern void megaturret_follow_platform(Moby *);
extern void megaturret_search_target(Moby *);
extern void megaturret_aim_at_target(Moby *);
extern void weapon_charge_sparks_update(Moby *);
extern void megaturret_fire_shot(Moby *);
extern void moby_blend_direction_update(Moby *);
extern void weapon_muzzle_effects_draw(Moby *);
extern s32 moby_teleport_fade_update(Moby *, s16 *, s16 *, void *, void *, s32, s32, s32, s32, s32);
extern void moby_set_far_drawing(Moby *, f32, f32, f32);
extern s32 projectile_collide_bounce(ProjectileSweep *, s32);
extern s32 joint_modifier_slot_acquire(Moby *, s32);
extern void joint_modifier_slot_release(s32);
extern s32 moby_list_add_free_slot(Table *, Moby *);
extern void slot_list_remove(Table *, s32);
extern s32 surface_bounce_group(s32);

/* A turret of the hero's: flies and is swept for a hit, unfolds on the ground or bursts on what it hit, then looks for
   targets and shoots until it is destroyed or its time is over. */
void megaturret_update(Moby *moby) {
    MegaTurretVars *vars = moby->vars;
    s32 options[2];
    ProjectileSweep sweep;
    vu0_q old;
    Moby *hit;
    s32 result, material;

    if (vars->owner == 0) {
        return;
    }
    weapon9_lob_list_keep_nearest_per_frame(vars->owner);
    if (moby->state >= 2 && moby->state <= 5) {
        moby_set_far_drawing(moby, 32.0f, -1.0f, 0.0f);
    }
    if (moby->state >= 2) {
        moby_settle_on_ground(moby);
    }
    switch (moby->state) {
    case 0:
        moby->state = 1;
        if (vars->fA4 != 0) {
            moby->scale = moby->class->scale * 1.2f;
        }
        vars->f90 = 150;
        moby->collision = 0;
        /* fall through */
    case 1:
        old = moby->position;
        moby->position = vu0_add_xyz(old, vars->velocity);
        projectile_path_follow_ground(vars->trail, &vars->velocity, &moby->position, vars->owner);
        projectile_offset_down(&moby->position, &vars->velocity, D_L01_0022199C * 0.00040000002f);
        options[0] = 0;
        options[1] = 0xC5A;
        sweep.start = old;
        sweep.end = moby->position;
        sweep.velocity = vars->velocity;
        sweep.moby = moby;
        sweep.options = options;
        sweep.mode = 2;
        sweep.radius = 0.13f;
        sweep.f40 = D_L01_002219B4;
        sweep.f44 = 0.5555556f;
        sweep.f48 = 0;
        sweep.f4C = 0;
        sweep.f50 = 1;
        sweep.f58 = 1;
        sweep.f5C = 0.0962f;
        result = projectile_collide_bounce(&sweep, vars->owner->player_index);
        moby->position = sweep.end;
        vars->velocity = sweep.velocity;
        if (result != 2) {
            break;
        }
        if (sweep.moby == 0 || (sweep.moby->class_id != 0xCB && sweep.moby->class_id != 0x24F8)) {
            vars->velocity = 0;
            vars->attached = sweep.moby;
            if (vars->attached != 0) {
                vec_unpack(vars->f74, vars->attached->position);
            }
            material = surface_bounce_group(sweep.material);
            if (material == 2) {
                vars->velocity = vu0_set_z(vars->velocity, vu0_const_x(0xBCF5C290));
                moby->state = 7;
                if (sweep.material == 0) {
                    water_disturb_surface(water_areas[0], D_L01_002238D8[0], 1, vec_x(moby->position), vec_y(moby->position), 0.5f, -0.35f);
                    hit = water_ripple_spawn(&moby->position, 3, 0, 2.0f, 1.025f);
                    if (hit != 0) {
                        hit->alpha = 0x70;
                    }
                }
            } else if (material == 1) {
                moby->state = 8;
            } else {
                vars->slot = moby_list_add_free_slot(&D_357D68, moby);
                if (D_357D68.active[vars->slot] != 0) {
                    moby->state = 2;
                    sound_play_class_on_moby_pal(1, 0, moby, 0x24F8);
                    moby_set_anim_flags(moby, 1, 0, 0, 0.0f);
                } else {
                    moby->state = 6;
                }
            }
            projectile_path_release(vars->trail);
            moby->collision = moby->class->collision;
        } else {
            vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F8CCCCD));
        }
        break;
    case 2:
        if (moby_compute_anim_time(moby) >= 6.5f) {
            object_set_random_heading(moby);
            moby_set_anim_flags(moby, 2, 0, 0, 0.0f);
            moby->state = 3;
        }
        break;
    case 3:
        megaturret_search_target(moby);
        goto attachment;
    case 4:
        megaturret_aim_at_target(moby);
        megaturret_fire_shot(moby);
    attachment:
        weapon_charge_sparks_update(moby);
        if (vars->attached != 0) {
            if (vars->attached->state != 0xFE) {
                if (vars->attached->state != 0xFD) {
                    break;
                }
            }
            moby->collision = 0;
            vars->trail = projectile_path_alloc(moby, &moby->position, vars->owner, 1.0f, 1.0f, 1.0f);
            moby->state = 1;
            vars->attached = 0;
        }
        break;
    case 5:
        if (moby_compute_anim_time(moby) <= 1.0f) {
            moby_set_anim_flags(moby, 0, 0, 0, 0.0f);
            moby->anim_speed = 1.0f;
            moby->state = 6;
        }
        break;
    case 6:
        if (D_357D68.active[vars->slot] != 0) {
            moby->state = 2;
            sound_play_class_on_moby_pal(1, 0, moby, 0x24F8);
            moby_set_anim_flags(moby, 1, 0, 0, 0.0f);
            vars->f48 = joint_modifier_slot_acquire(moby, 0);
        }
        break;
    case 7:
        weapon9_lob_move(moby);
        megaturret_spawn_sink_particle(moby);
        break;
    case 8:
        sound_play_class_on_moby_pal(3, 0, moby, 0x24F8);
        explosion_small_spawn(moby, moby->position, -1, 0.5f, 13.0f);
        moby->state = 9;
        moby->flags |= 0x41;
        break;
    case 9: {
        s32 none = -1;

        if (vars->f48 != none) {
            joint_modifier_slot_release(vars->f48);
        }
        if (vars->slot != none) {
            slot_list_remove(&D_357D68, vars->slot);
        }
        moby_delete_pal(moby);
        return;
    }
    case 10:
        if (vars->f9E == 2) {
            func_00474368(moby, 3, -1);
        } else {
            moby_teleport_fade_update(moby, &vars->f9C, &vars->f9E, vars->f80, moby->fF0, 2, 3, 37, 0xFF8040, 0x8F1010);
        }
        break;
    case 11:
        break;
    }
    if (moby->state == 3 || moby->state == 4) {
        moby_blend_direction_update(moby);
    }
    timer_tick_seconds(&vars->f5C);
    if (timer_tick_pal(&vars->f40) || vars->owner->state == 0x71) {
        if (moby->state != 9) {
            moby->state = 8;
        }
    }
    if (moby->state == 3 || moby->state == 4) {
        megaturret_joint_collision_check(moby);
        if (D_357D68.active[vars->slot] == 0) {
            moby_set_anim_flags(moby, 1, 0, 0, 9.0f);
            moby->state = 5;
            moby->anim_speed = -1.0f;
            joint_modifier_slot_release(vars->f48);
            vars->f48 = -1;
            vars->f4C = 1;
            vars->f50 = 0;
            vars->f44 = 0;
            vars->f64 = 0;
            vars->f30 = vars->f10;
            vars->f20 = vars->f10;
        }
    }
    if (moby->state < 8 && vars->attached != 0) {
        if (vars->attached->class != 0) {
            megaturret_follow_platform(moby);
        } else {
            vars->attached = 0;
        }
    }
    if (timer_tick_pal(&vars->f44) == 0) {
        callback_list_append_pal(draw_callbacks, weapon_muzzle_effects_draw, moby);
    }
}
