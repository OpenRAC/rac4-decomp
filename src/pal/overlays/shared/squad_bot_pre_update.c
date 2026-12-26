/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct Order {
    s32 kind;
    Moby *target;
} Order;

typedef struct Motion {
    f32 f0;
    s32 f4;
    u8 pad8[0x10];
    Moby *source;
    u8 pad1C[0xE];
    s16 f2A;
} Motion;

typedef struct Vars {
    u8 pad0[0x50];
    f32 health;
    s32 max_health;
    u8 pad58[0x40];
    s32 f98;
    u8 pad9C[0x44];
    s32 fE0;
    u8 padE4[0x14];
    s32 fF8;
    u8 padFC[4];
    s16 f100;
    u8 pad102[0x1E];
    void *f120;
    s32 f124;
    u8 pad128[0x48];
    f32 f170;
    u8 pad174[0x54];
    s32 f1C8;
    u8 pad1CC[0xD7];
    u8 f2A3;
    u8 pad2A4[0x7C];
    s32 prey;
    u8 pad324[0xA];
    s16 f32E;
    u8 pad330[0x88];
    s16 f3B8;
    u8 pad3BA[0x2B6];
    u8 override_state;
    u8 pad671;
    u8 slot;
    u8 pad673[2];
    u8 run;
    u8 pad676[3];
    u8 f679;
    u8 pad67A[8];
    u8 f682;
    u8 model_part;
    u8 skin;
    u8 pad685[4];
    u8 f689;
    u8 pad68A[0x1C];
    s16 f6A6;
    u8 pad6A8[4];
    s16 f6AC;
    u8 pad6AE[0xE];
    Order *order;
    u8 pad6C0[4];
    Moby *cover;
    Moby *shadow;
    u8 pad6CC[8];
    s32 line;
    u8 pad6D8[4];
    s32 f6DC;
    u8 pad6E0[0x10];
    vu0_q home;
    u8 pad700[0x10];
    vu0_q place;
    u8 pad720[0x10];
    s32 f730;
    u8 pad734[8];
    s32 f73C;
    u8 pad740[0x18];
    f32 f758;
    u8 pad75C[4];
    f32 drop;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x10];
    u8 f31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x2A];
    s32 color;
    u8 pad64[3];
    u8 f67;
    u8 previous_state;
    u8 state_type;
    u8 pad6A[0x42];
    Vars *vars;
    u8 padB0[8];
    Moby *owner;
    s16 class_id;
    u8 flags;
    u8 padBF;
    vu0_q axes[3];
};

typedef struct Player {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x23C];
    Moby *f2EC;
    u8 pad2F0[0x22DC];
    s32 f25CC;
    u8 pad25D0[4];
    s32 f25D4;
} Player;

typedef struct Squad {
    u8 pad0;
    u8 f1;
    u8 pad2[0x1A];
    s32 attacker_count;
    u8 pad20[8];
    s32 f28;
    u8 pad2C[0xD4];
    u8 f100[0xD0];
    Moby *members[4];
    s32 f1E0[4];
    s32 idle;
} Squad;

typedef struct Line {
    u8 pad0[0xC];
    u16 id;
    u8 padE[2];
} Line;

extern s32 game_frame_count;
extern s32 game_state;
extern s32 current_level;
extern s32 D_0021F218;
extern Player *current_hero;
extern u8 message_voice_stream;
extern Line *D_00221484;
extern u8 D_00221318;
f32 D_L01_00221D90 = -1.0f;
extern f32 D_L01_00221D94;
extern f32 D_L01_00221D98;
extern s32 D_L01_0024AE3C[];

extern Squad *squad_get_pal(void);
extern s32 squad_bot_init(Moby *);
extern void squad_update(void);
extern s32 func_L00_005A1078(void);
extern s32 moby_mover_hold_position(Moby *);
extern void squad_bot_update_common(Moby *);
extern s32 func_004892E0(Moby *);
extern s32 moby_handle_hit(Moby *);
extern s32 sound_play_moby_pal(s32, u32, void *);
extern void squad_bot_say_health_line(Moby *, f32);
extern f32 rand_range_pal(f32, f32);
extern void spawn_scaled_spark_burst(Moby *, f32);
extern void moby_set_interact_record(Moby *, s32, s32, s32, s32);
extern s32 squad_command_is_available(s32);
extern void sound_stop_by_index(s32, Moby *);
extern s32 moby_get_action_pal(Moby *);
extern s32 moby_set_far_drawing(Moby *, f32, f32, f32);
extern void moby_update_tint(Moby *, s32);
extern void func_L01_005AC970(Moby *, s32, s32);
extern void squad_bot_update_orders(Moby *);
extern s32 bot_model_part_get_selected(s32);
extern void squad_bot_set_visible_part(Moby *, s32);
extern s32 bot_skin_get_selected(s32);
extern void func_L01_004A4B00(Moby *, s32);
extern void moby_motion_set_collision_size(Moby *, f32, f32, f32, f32);
extern void moby_motion_set_speed_params(Moby *, f32, f32, f32, f32, f32, f32, f32);
extern void squad_bot_say_mission_line(Moby *);
extern void squad_bot_say_attacker_count_line(Moby *, s32);
extern void func_00474368(Moby *, s32, s32);
extern s32 func_L01_005B93B8(Moby *, Moby *);
extern void frame_queue_push(Moby *);
extern Motion *moby_get_damage_vars_pal(s32);
extern s32 moby_get_target_flags(s32);
extern s32 squad_bot_get_weapon_for_source(Moby *, Moby *);
extern void squad_bot_say_weapon_line(Moby *, s32);
extern void moby_release_attack_slot(Moby *);
extern void target_list_update(Moby *);
extern vu0_q squad_get_member_goal_pal(s32);
extern Moby *squad_bot_find_target(Moby *, vu0_q);
extern void squad_bot_find_spot_behind_target(Moby *, Moby **, vu0_q *);
extern Motion *moby_get_motion_vars_pal(Moby *);
extern s32 moby_get_jump_state_pal(Moby *);
extern s32 func_L01_004A7770(Moby *);
extern void squad_notice_add_for_moby(Moby *, s32);
extern s32 squad_member_goal_is_visible(s32);
extern s32 message_index_find(s32);
extern s32 voice_stream_get_sound_id(void *, s32, s32 *);
extern s32 message_is_pending(s16);
extern f32 math_sin(f32);
extern s32 color_mix_pal(s32, s32, f32);
extern void moby_draw_glow_marker(Moby *);
extern void callback_list_append_pal(void *, void *, Moby *);
extern void spawn_spark_trails(Moby *, f32);
extern s32 rand_below_pal(s32);
extern void moby_damage_queue_hit_default_direction(Moby *, s32, s32, vu0_q, f32);

/* A flag of one byte. As a plain u8 or s32 the compiler makes a compare of it; the disc has the branch and the mask. */
typedef struct Flag {
    u8 on;
} Flag;

/* The square of the distance between two points on the ground. */
static __inline__ f32 ground_distance(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    b = vu0_sub_xyz(a, b);
    sum[0] = vu0_sum_xy(vu0_mul(b, b));
    return vu0_read_x(sum[0]);
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(sum[0]);
}

/* A value that swings between 0 and 1. */
static __inline__ f32 swing(s32 period) {
    f32 wave = math_sin(game_frame_count % period / (f32)period * 6.2831855f - 3.1415927f);

    return (wave + 1.0f) * 0.5f + 0.0f;
}

/* A number of the object's own, to spread the work over the frames. */
static __inline__ s32 phase_of(const Moby *moby) {
    return (s32)moby >> 8;
}

/* It fell below the level's ground. */
static __inline__ s32 has_sunk(const Moby *moby, const Vars *vars) {
    return vec_z(moby->pos) < 0.0f && vars->override_state == 0;
}

/* Whether it is too far away, or stuck, and may be sent back. */
static __inline__ s32 is_lost(Moby *moby, const Vars *vars, s32 far) {
    Flag lost;

    lost.on = 0;
    if ((vars->f100 > 50 || (moby_get_motion_vars_pal(moby)->f4 & 0x400) || ground_distance(moby->pos, vars->home) > 1600.0f || far) &&
        !vars->override_state && game_frame_count > 500 && !func_L00_005A1078() && moby->state != 24 && moby_get_motion_vars_pal(moby) != NULL &&
        !(moby_get_motion_vars_pal(moby)->f4 & 0x100) && vars->f6DC == 0 && squad_member_goal_is_visible(vars->slot)) {
        lost.on = 1;
    }
    return lost.on;
}

/* The update of a member of the player's squad, once a frame. */
s32 squad_bot_pre_update(Moby *moby) {
    Vars *vars = moby->vars;
    Squad *squad = squad_get_pal();
    f32 before;
    s32 far;
    s32 speaking;

    if (game_frame_count == 0) {
        return 0;
    }
    if (moby->state == 0 && !squad_bot_init(moby)) {
        return 0;
    }
    if (game_state == 2) {
        moby->f31 = 0;
        moby->mode_flags |= 1;
        if (vars->shadow != NULL) {
            vars->shadow->mode_flags |= 1;
            vars->shadow->f31 = 0;
        }
        return 0;
    }
    moby->f31 = 1;
    moby->mode_flags &= ~1;
    if (vars->shadow != NULL) {
        vars->shadow->mode_flags &= ~1;
        vars->shadow->f31 = 1;
    }
    if (moby->state == 25) {
        squad_update();
        return 1;
    }
    if (func_L00_005A1078()) {
        moby_mover_hold_position(moby);
        squad_bot_update_common(moby);
        return 0;
    }
    if (vars->override_state != moby->state) {
        vars->override_state = 0;
    }
    if (vars->override_state) {
        vars->fE0 &= ~0x40;
    } else {
        vars->fE0 |= 0x40;
    }
    vars->f170 = 1.0f;
    if (vars->f2A3) {
        vars->f2A3--;
    }
    if (current_level == 11 && D_0021F218 == 2) {
        if (!func_004892E0(moby)) {
            vars->fE0 &= ~0x2000;
        } else {
            vars->fE0 |= 0x2000;
        }
    }
    before = vars->health;
    moby_handle_hit(moby);
    if (vars->health < before) {
        sound_play_moby_pal(21, 0, moby);
        if (vars->health > 0.0f) {
            squad_bot_say_health_line(moby, before - vars->health);
        } else if (before - vars->health > vars->health * 0.25f) {
            spawn_scaled_spark_burst(moby, rand_range_pal(0.0f, 1.0f));
        }
    }
    if (moby->state == 22) {
        moby_set_interact_record(moby, 9, 1, 1, 0);
    } else if (vars->health < vars->max_health) {
        moby_set_interact_record(moby, 3, 1, 1, 0);
    } else {
        moby_set_interact_record(moby, 3, 0, 1, 0);
    }
    if (vars->order != NULL && vars->order->kind != 11 && vars->order->kind != 3 && squad_command_is_available(11) &&
        squad->members[vars->slot ^ 1] != NULL && !(squad->f1E0[vars->slot ^ 1] & 1)) {
        moby_set_interact_record(moby, 11, 1, 1, 0);
    }
    if (vars->f6AC != 0) {
        vars->f98 = 50;
    } else {
        vars->f98 = 10;
    }
    if (moby->state != 18 && vars->f730 != -1) {
        vars->f730 = -1;
        sound_stop_by_index(15, moby);
    } else if (vars->f73C != -1 && (moby->state != 15 || moby_get_action_pal(moby) != 6)) {
        vars->f73C = -1;
        sound_stop_by_index(16, moby);
    }
    moby_set_far_drawing(moby, 24.0f, -1.0f, 0.0f);
    moby_update_tint(moby, 0);
    if (moby->state_type != 5) {
        func_L01_005AC970(moby, 3, -1);
    }
    squad_update();
    squad_bot_update_orders(moby);
    if (vars->model_part != bot_model_part_get_selected(vars->slot)) {
        squad_bot_set_visible_part(moby, bot_model_part_get_selected(vars->slot));
    }
    if (vars->skin != bot_skin_get_selected(vars->slot)) {
        func_L01_004A4B00(moby, bot_skin_get_selected(vars->slot));
    }
    if (moby->state == 22 || moby->state == 23) {
        return 1;
    }
    if (moby->previous_state == 2 && moby->state != 11) {
        moby->previous_state = moby->state;
        moby_motion_set_collision_size(moby, 1.2f, 1.0f, 2.0f, 3.0f);
        moby_motion_set_speed_params(moby, 0.028f, 0.028f, 0.6f, 0.6f, 0.6f, 0.6f, 0.6f);
    }
    if (vars->f679 == 1 && !vars->f682 && !func_L00_005A1078() && game_frame_count > 100) {
        squad_bot_say_mission_line(moby);
    }
    if ((game_frame_count & 15) == (phase_of(moby) & 15)) {
        squad_bot_say_attacker_count_line(moby, squad->attacker_count);
    }
    moby->pos = vu0_sub_z(moby->pos, vu0_load_x(vars->drop));
    if ((u8)has_sunk(moby, vars)) {
        func_00474368(moby, 11, -1);
    }
    vars->f120 = squad->f100;
    vars->f124 = squad->f28;
    func_L01_005B93B8(moby, NULL);
    if (vars->cover != NULL) {
        vu0_q there = vars->cover->pos;

        if (dot(vu0_sub_xyz(moby->pos, there), vu0_sub_xyz(vars->home, there)) > 0.0f) {
            func_L01_005B93B8(moby, vars->cover);
        }
    }
    if (moby->state != 24 && moby->state_type != 5) {
        frame_queue_push(moby);
    }
    if (vars->prey) {
        Motion *hit = moby_get_damage_vars_pal(vars->prey);
        Moby *m, *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

        if (hit != NULL && hit->f0 <= 0.0f && (m = hit->source) != NULL && ((p1 = m->owner) != NULL ?
             ((p2 = p1->owner) != NULL ?
              ((p3 = p2->owner) != NULL ?
               ((p4 = p3->owner) != NULL ?
                ((p5 = p4->owner) != NULL ?
                 ((p6 = p5->owner) != NULL ?
                  ((p7 = p6->owner) != NULL ?
                   ((p8 = p7->owner) != NULL ? p8 : p7) : p6) : p5) : p4) : p3) : p2) : p1) : m) == moby &&
            moby_get_target_flags(vars->prey) != 16) {
            squad_bot_say_weapon_line(moby, squad_bot_get_weapon_for_source(moby, hit->source));
            if (vars->f32E <= 0) {
                moby_release_attack_slot(moby);
            }
        }
    }
    if (moby->state == 5 && vars->f32E <= 0) {
        moby_release_attack_slot(moby);
    }
    target_list_update(moby);
    {
        vu0_q place = squad_get_member_goal_pal(vars->slot);

        if (ground_distance(place, vars->place) > 1.0f) {
            vars->place = place;
        }
    }
    vars->cover = squad_bot_find_target(moby, vars->place);
    if (vars->cover != NULL) {
        squad_bot_find_spot_behind_target(moby, &vars->cover, &vars->place);
        if (vars->cover != NULL) {
            vars->cover->f67 = 10;
        }
    }
    if (squad->f1 == 0) {
        f32 reach = 8.0f;
        Flag run;

        if (moby->state_type == 2) {
            reach = 12.0f;
        }
        if (vars->cover != NULL) {
            reach += 3.2f;
        }
        run.on = 0;
        if (vars->f6A6 > 0 || ground_distance(vars->place, vars->home) > reach * reach || current_hero->f25D4 == 14 ||
            current_hero->f25CC == 0x83 || (vars->f1C8 >= 0 && ((vars->fF8 >> vars->f1C8) & 1)) ||
            (moby_get_motion_vars_pal(moby)->f4 & 0x400)) {
            run.on = 1;
        }
        vars->run = run.on;
        if (run.on && moby->state_type < 3 && ground_distance(moby->pos, vars->place) < 1.0f) {
            vars->run = 0;
        }
        if (current_hero->f25CC == 0x98 || current_hero->f25CC == 0x31 || squad->idle) {
            vars->run = 1;
        }
    }
    if (current_level == 1) {
        Moby *ride = current_hero->f2EC;

        if (ride != NULL && ride->class_id == 0x2643) {
            const vu0_q *axes;
            f32 side;
            vu0_q sum, across;

            sum = vu0_scale_xyz(ride->axes[0], vu0_load_x(D_L01_00221D90));
            axes = ride->axes;
            side = D_L01_00221D94;
            across = axes[1];
            if (vars->slot) {
                side = -side;
            }
            sum = vu0_add_xyz(sum, vu0_scale_xyz(across, vu0_float_x(side)));
            sum = vu0_add_xyz(sum, vu0_scale_xyz(axes[2], vu0_load_x(D_L01_00221D98)));
            vars->place = vu0_add_xyz(sum, ride->pos);
            moby->vars->f758 = 0.5f;
            vars->run = 1;
        }
    }
    if ((game_frame_count & 31) == (phase_of(moby) & 31) && vars->health > 0.0f && vars->health < vars->max_health * 0.45f &&
        !moby_get_action_pal(moby) && !moby_get_jump_state_pal(moby) && !func_L01_004A7770(moby) && !vars->prey && vars->f3B8 == 3) {
        squad_notice_add_for_moby(moby, 0);
    }
    far = 0;
    if (squad->idle > 8 && ground_distance(moby->pos, vars->place) > 4.0f) {
        far = 1;
    }
    if (far) {
        vars->f6DC = 0;
    }
    {
        if (is_lost(moby, vars, far)) {
            func_00474368(moby, 11, -1);
        }
    }
    speaking = 0;
    if (vars->line != -1) {
        s32 index = message_index_find(vars->line);

        if (index >= 0) {
            s32 playing;

            voice_stream_get_sound_id(&message_voice_stream, D_L01_0024AE3C[0], &playing);
            if (playing == (D_00221484[index].id & 0x7FFF)) {
                speaking = 1;
            } else if (!message_is_pending(vars->line)) {
                vars->line = -1;
            }
        } else {
            vars->line = -1;
        }
    }
    if (speaking) {
        moby->color = color_mix_pal(0xFFFFFFFF, 0x80404040, swing(15));
        callback_list_append_pal(&D_00221318, moby_draw_glow_marker, moby);
    } else {
        moby->color = color_mix_pal(0x80808080, 0x80404040, swing(120));
    }
    if (vars->f689) {
        spawn_spark_trails(moby, 0.5f);
        if ((game_frame_count & 63) == (phase_of(moby) & 63) && rand_below_pal(4)) {
            spawn_scaled_spark_burst(moby, rand_range_pal(0.25f, 0.75f));
        }
        if (moby->flags & 4) {
            Motion *motion = moby_get_damage_vars_pal((s32)moby);

            if (motion != NULL) {
                motion->f2A = 0;
                motion->f4 = 100;
                motion->f0 = motion->f4;
            }
            moby_damage_queue_hit_default_direction(moby, 0, 0x800, current_hero->pos, 1000.0f);
        }
    }
    return 1;
}
