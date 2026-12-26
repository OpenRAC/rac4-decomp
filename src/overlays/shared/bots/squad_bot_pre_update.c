/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    s32 kind;
} Order;

typedef struct {
    u8 pad000[0x50];
    f32 health;
    s32 maxHealth;
    u8 pad058[0x40];
    s32 f98;
    u8 pad09C[0x44];
    s32 fE0;
    u8 pad0E4[0x14];
    s32 fF8;
    u8 pad0FC[4];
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
    Moby *prey;
    u8 pad324[0xA];
    s16 f32E;
    u8 pad330[0x88];
    s16 f3B8;
    u8 pad3BA[0x2B6];
    u8 override_state;
    u8 pad671;
    u8 slot;
    u8 pad673[2];
    u8 running;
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
    Moby *f6C8;
    u8 pad6CC[8];
    s32 text;
    u8 pad6D8[4];
    s32 f6DC;
    u8 pad6E0[0x10];
    vu0_q home;
    u8 pad700[0x10];
    vu0_q goal;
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
    u8 pad00[0x10];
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
    s16 kind;
    u8 flags;
    u8 padBF;
    vu0_q axes[3];
};

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad002[0x1A];
    s32 attacker_count;
    u8 pad020[8];
    s32 f28;
    u8 pad02C[0xD4];
    u8 f100[0xD0];
    Moby *members[4];
    s32 f1E0[4];
    s32 idle;
} Squad;

typedef struct {
    f32 now;
    s32 most;
    u8 pad08[0x10];
    Moby *source;
    u8 pad1C[0xE];
    s16 f2A;
} Health;

typedef struct {
    s32 f0;
    s32 flags;
} Motion;

typedef struct {
    u8 pad0000[0xA0];
    vu0_q pos;
    u8 pad00B0[0x23C];
    Moby *ride;
    u8 pad02F0[0x22DC];
    s32 state;
    s32 substate;
    s32 state_type;
} Hero;

typedef struct {
    u8 pad00[0x1C];
    s32 handle;
} Voice;

typedef struct {
    u8 pad00[0xC];
    u16 sound;
    u8 pad0E[2];
} Message;

typedef struct {
    u8 on;
} Flag;

extern s32 game_state;
extern s32 game_frame_count;
extern s32 current_level;
extern Hero *current_hero;
extern s32 current_mission;
f32 squad_bot_ride_goal_offsets[2] = {-1.0f, 2.5f};
extern f32 D_00221CE8;
extern s32 D_00222A98[2];
extern Message *D_00222C24;
extern s32 message_voice_stream[2];
extern Voice message_playback_state[];

extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern f32 math_sin(f32);
extern s32 color_mix(s32, s32, f32);
extern s32 message_is_pending(s16);
extern s32 message_index_find(s32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern Motion *moby_get_motion_vars(Moby *);
extern Health *moby_get_damage_vars(Moby *);
extern void moby_update_tint(Moby *, s32);
extern s16 moby_get_target_flags(Moby *);
extern void moby_release_attack_slot(Moby *);
extern void squad_notice_add_for_moby(Moby *, s32);
extern s32 squad_command_is_available(s32);
extern s32 bot_skin_get_selected(s32);
extern s32 bot_model_part_get_selected(s32);
extern Squad *squad_get(void);
extern s32 moby_mover_hold_position(Moby *);
extern s32 moby_get_action(Moby *);
extern s32 moby_get_jump_state(Moby *);
extern s32 func_00488828(Moby *);
extern void moby_motion_set_collision_size(Moby *, f32, f32, f32, f32);
extern void moby_motion_set_speed_params(Moby *, f32, f32, f32, f32, f32, f32, f32);
extern void sound_stop_by_index(s32, Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern s32 func_L00_005A00F8(void);
extern void moby_damage_queue_hit_default_direction(Moby *, f32, s32, s32, vu0_q);
extern void frame_queue_push(Moby *);
extern void recent_weapons_try_add_level(Moby *, s32, s32);
extern s32 squad_bot_init(Moby *);
extern s32 squad_bot_update_common(Moby *);
extern void squad_bot_set_visible_part(Moby *, s32);
extern void func_L01_004A31C0(Moby *, s32);
extern void spawn_spark_trails(Moby *, f32);
extern void spawn_scaled_spark_burst(Moby *, f32);
extern void squad_bot_update_orders(Moby *);
extern void moby_draw_glow_marker(Moby *);
extern Moby *squad_bot_find_target(Moby *, vu0_q);
extern void squad_bot_find_spot_behind_target(Moby *, Moby **, vu0_q *);
extern s32 func_L01_004A5E00(Moby *);
extern s32 squad_bot_get_weapon_for_source(Moby *, Moby *);
extern void squad_bot_say_weapon_line(Moby *, s32);
extern void squad_bot_say_mission_line(Moby *);
extern void squad_bot_say_attacker_count_line(Moby *, s32);
extern void squad_bot_say_health_line(Moby *, f32);
extern s32 moby_set_far_drawing(Moby *, f32, f32, f32);
extern void target_list_update(Moby *);
extern void moby_set_interact_record(Moby *, s32, s32, s32, s32);
extern vu0_q squad_get_member_goal(u32);
extern s32 squad_member_goal_is_visible(s32);
extern void squad_update(void);
extern s32 moby_handle_hit(Moby *);
extern s32 func_L01_005B4EB0(Moby *, Moby *);
extern s32 voice_stream_get_sound_id(void *, s32, s32 *);

/* The last of the owners of a moby, following at most eight of them. */
#define TOP(o) \
    ((o)->owner != NULL \
     ? ((o)->owner->owner != NULL \
        ? ((o)->owner->owner->owner != NULL \
           ? ((o)->owner->owner->owner->owner != NULL \
              ? ((o)->owner->owner->owner->owner->owner != NULL \
                 ? ((o)->owner->owner->owner->owner->owner->owner != NULL \
                    ? ((o)->owner->owner->owner->owner->owner->owner->owner != NULL \
                       ? ((o)->owner->owner->owner->owner->owner->owner->owner->owner != NULL ? (o)->owner->owner->owner->owner->owner->owner->owner->owner : (o)->owner->owner->owner->owner->owner->owner->owner) \
                       : (o)->owner->owner->owner->owner->owner->owner) \
                    : (o)->owner->owner->owner->owner->owner) \
                 : (o)->owner->owner->owner->owner) \
              : (o)->owner->owner->owner) \
           : (o)->owner->owner) \
        : (o)->owner) \
     : (o))

/* The square of the distance between two points on the ground. */
static inline f32 ground_distance(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    a = vu0_sub_xyz(a, b);
    sum[0] = vu0_sum_xy(vu0_mul(a, a));
    return vu0_read_x(sum[0]);
}

/* The dot product of two vectors. */
static inline f32 dot(vu0_q a, vu0_q b) {
    vu0_q sum[1];
    s32 acc;

    sum[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(sum[0]);
}

/* Whether a member of the squad has fallen out of the level. */
static inline u8 has_fallen(Moby *moby, Vars *vars) {
    Flag result;

    result.on = 0;
    if (vec_z(moby->pos) < 0.0f) {
        result.on = vars->override_state == 0;
    }
    return result.on;
}

/* A value that swings between zero and one, once in a number of frames. */
static inline f32 pulse(s32 period) {
    return (math_sin((f32)(game_frame_count % period) / (f32)period * 6.2831855f - 3.1415927f) + 1.0f) * 0.5f + 0.0f;
}

/* The offset to the side of a slot of the squad: the second one is on the other side. */
static inline f32 side_of(Vars *vars, f32 side) {
    if (vars->slot != 0) {
        side = -side;
    }
    return side;
}

/* The square of the distance from the home of a member to its goal. */
static inline f32 goal_distance(const Vars *vars) {
    vu0_q home = vars->home;

    return ground_distance(vars->goal, home);
}

/* Whether a member of the squad has to run to its goal. */
static inline s32 has_to_run(Moby *moby, Vars *vars, f32 reach) {
    s32 result = 0;

    if (vars->f6A6 > 0 || goal_distance(vars) > reach * reach || current_hero->state_type == 14 ||
        current_hero->state == 0x83 || (vars->f1C8 >= 0 && ((vars->fF8 >> vars->f1C8) & 1)) ||
        (moby_get_motion_vars(moby)->flags & 0x400)) {
        result = 1;
    }
    return result;
}

/* Whether the squad has stood still for a while and the member is not where it should be. */
static inline s32 is_left_behind(Moby *moby, Vars *vars, Squad *squad) {
    s32 result = 0;

    if (squad->idle > 10 && ground_distance(moby->pos, vars->goal) > 4.0f) {
        result = 1;
    }
    return result;
}

/* Whether a member of the squad should be brought back to the player. */
static inline u8 has_to_return(Moby *moby, Vars *vars, s32 left) {
    Flag result;

    result.on = 0;
    if ((vars->f100 > 60 || (moby_get_motion_vars(moby)->flags & 0x400) || ground_distance(moby->pos, vars->home) > 1600.0f || left) &&
        vars->override_state == 0 && game_frame_count > 600 && !func_L00_005A00F8() && moby->state != 0x18 && moby_get_motion_vars(moby) != 0 &&
        !(moby_get_motion_vars(moby)->flags & 0x100) && vars->f6DC == 0 && squad_member_goal_is_visible(vars->slot)) {
        result.on = 1;
    }
    return result.on;
}

/* Updates what a member of the player's squad does in every state: its orders, target, goal, health and colour. Returns 0 when nothing else is to be done. */
s32 squad_bot_pre_update(Moby *moby) {
    Vars *vars = moby->vars;
    Squad *squad = squad_get();
    f32 health;
    s32 left;
    s32 speaking;
    vu0_q spot;

    if (game_frame_count == 0) {
        return 0;
    }
    if (moby->state == 0 && !squad_bot_init(moby)) {
        return 0;
    }
    if (game_state == 2) {
        moby->f31 = 0;
        moby->mode_flags |= 1;
        if (vars->f6C8 != 0) {
            vars->f6C8->mode_flags |= 1;
            vars->f6C8->f31 = 0;
        }
        return 0;
    }
    moby->f31 = 1;
    moby->mode_flags &= 0xFFFE;
    if (vars->f6C8 != 0) {
        vars->f6C8->mode_flags &= 0xFFFE;
        vars->f6C8->f31 = 1;
    }
    if (moby->state == 0x19) {
        squad_update();
        return 1;
    }
    if (func_L00_005A00F8()) {
        moby_mover_hold_position(moby);
        squad_bot_update_common(moby);
        return 0;
    }
    if (vars->override_state != moby->state) {
        vars->override_state = 0;
    }
    if (vars->override_state != 0) {
        vars->fE0 &= ~0x40;
    } else {
        vars->fE0 |= 0x40;
    }
    vars->f170 = 1.0f;
    if (vars->f2A3 != 0) {
        vars->f2A3--;
    }
    if (current_level == 11 && current_mission == 2) {
        if (func_00488828(moby) == 0) {
            vars->fE0 &= ~0x2000;
        } else {
            vars->fE0 |= 0x2000;
        }
    }
    health = vars->health;
    moby_handle_hit(moby);
    if (vars->health < health) {
        sound_play_moby(0x15, 0, moby);
        if (vars->health > 0.0f) {
            squad_bot_say_health_line(moby, health - vars->health);
        } else if (health - vars->health > vars->health * 0.25f) {
            spawn_scaled_spark_burst(moby, rand_range(0.0f, 1.0f));
        }
    }
    if (moby->state == 0x16) {
        moby_set_interact_record(moby, 9, 1, 1, 0);
    } else if (vars->health < (f32)vars->maxHealth) {
        moby_set_interact_record(moby, 3, 1, 1, 0);
    } else {
        moby_set_interact_record(moby, 3, 0, 1, 0);
    }
    if (vars->order != 0 && vars->order->kind != 11 && vars->order->kind != 3 && squad_command_is_available(11)) {
        s32 other = vars->slot ^ 1;

        if (squad->members[other] != 0 && !(squad->f1E0[other] & 1)) {
            moby_set_interact_record(moby, 11, 1, 1, 0);
        }
    }
    if (vars->f6AC != 0) {
        vars->f98 = 50;
    } else {
        vars->f98 = 10;
    }
    if (moby->state != 0x12 && vars->f730 != -1) {
        vars->f730 = -1;
        sound_stop_by_index(15, moby);
    } else if (vars->f73C != -1 && (moby->state != 15 || moby_get_action(moby) != 6)) {
        vars->f73C = -1;
        sound_stop_by_index(16, moby);
    }
    moby_set_far_drawing(moby, 24.0f, -1.0f, 0.0f);
    moby_update_tint(moby, 0);
    if (moby->state_type != 5) {
        recent_weapons_try_add_level(moby, 3, -1);
    }
    squad_update();
    squad_bot_update_orders(moby);
    if (vars->model_part != bot_model_part_get_selected(vars->slot)) {
        squad_bot_set_visible_part(moby, bot_model_part_get_selected(vars->slot));
    }
    if (vars->skin != bot_skin_get_selected(vars->slot)) {
        func_L01_004A31C0(moby, bot_skin_get_selected(vars->slot));
    }
    if (moby->state == 0x16 || moby->state == 0x17) {
        return 1;
    }
    if (moby->previous_state == 2 && moby->state != 11) {
        moby->previous_state = moby->state;
        moby_motion_set_collision_size(moby, 1.2f, 1.0f, 2.0f, 3.0f);
        moby_motion_set_speed_params(moby, 0.019444445f, 0.019444445f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f);
    }
    if (vars->f679 == 1 && vars->f682 == 0 && !func_L00_005A00F8() && game_frame_count > 120) {
        squad_bot_say_mission_line(moby);
    }
    if ((game_frame_count & 0xF) == (((s32)moby >> 8) & 0xF)) {
        squad_bot_say_attacker_count_line(moby, squad->attacker_count);
    }
    moby->pos = vu0_sub_z(moby->pos, vu0_load_x(vars->drop));
    if (has_fallen(moby, vars)) {
        moby_set_state(moby, 11, -1);
    }
    vars->f120 = squad->f100;
    vars->f124 = squad->f28;
    func_L01_005B4EB0(moby, 0);
    if (vars->cover != 0) {
        vu0_q at = vars->cover->pos;

        if (dot(vu0_sub_xyz(moby->pos, at), vu0_sub_xyz(vars->home, at)) > 0.0f) {
            func_L01_005B4EB0(moby, vars->cover);
        }
    }
    if (moby->state != 0x18 && moby->state_type != 5) {
        frame_queue_push(moby);
    }
    if (vars->prey != 0) {
        Health *hit = moby_get_damage_vars(vars->prey);

        if (hit != 0 && hit->now <= 0.0f && hit->source != 0 && TOP(hit->source) == moby && moby_get_target_flags(vars->prey) != 16) {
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
    spot = squad_get_member_goal(vars->slot);
    if (ground_distance(spot, vars->goal) > 1.0f) {
        vars->goal = spot;
    }
    vars->cover = squad_bot_find_target(moby, vars->goal);
    if (vars->cover != 0) {
        squad_bot_find_spot_behind_target(moby, &vars->cover, &vars->goal);
        if (vars->cover != 0) {
            vars->cover->f67 = 10;
        }
    }
    if (squad->f1 == 0) {
        f32 reach = 8.0f;
        s32 run;

        if (moby->state_type == 2) {
            reach = 12.0f;
        }
        if (vars->cover != 0) {
            reach += 3.2f;
        }
        run = has_to_run(moby, vars, reach);
        vars->running = run;
        if ((u8)run && moby->state_type < 3 && ground_distance(moby->pos, vars->goal) < 1.0f) {
            vars->running = 0;
        }
        if (current_hero->state == 0x98 || current_hero->state == 0x31 || squad->idle != 0) {
            vars->running = 1;
        }
    }
    if (current_level == 1) {
        Moby *ride = current_hero->ride;

        if (ride != 0 && ride->kind == 0x2643) {
            vu0_q place = vu0_scale_xyz(ride->axes[0], vu0_load_x(squad_bot_ride_goal_offsets[0]));
            vu0_q *axes = ride->axes;

            place = vu0_add_xyz(place, vu0_scale_xyz(axes[1], vu0_float_x(side_of(vars, squad_bot_ride_goal_offsets[1]))));
            place = vu0_add_xyz(place, vu0_scale_xyz(axes[2], vu0_load_x(D_00221CE8)));
            place = vu0_add_xyz(place, ride->pos);
            vars->goal = place;
            moby->vars->f758 = 0.5f;
            vars->running = 1;
        }
    }
    if ((game_frame_count & 0x1F) == (((s32)moby >> 8) & 0x1F) && vars->health > 0.0f && vars->health < (f32)vars->maxHealth * 0.45f &&
        !moby_get_action(moby) && !moby_get_jump_state(moby) && !func_L01_004A5E00(moby) && vars->prey == 0 && vars->f3B8 == 3) {
        squad_notice_add_for_moby(moby, 0);
    }
    left = is_left_behind(moby, vars, squad);
    if (left) {
        vars->f6DC = 0;
    }
    if (has_to_return(moby, vars, left)) {
        moby_set_state(moby, 11, -1);
    }
    speaking = 0;
    if (vars->text != -1) {
        s32 row = message_index_find(vars->text);
        s32 sound;

        if (row >= 0) {
            voice_stream_get_sound_id(message_voice_stream, message_playback_state[0].handle, &sound);
            if (sound == (D_00222C24[row].sound & 0x7FFF)) {
                speaking = 1;
            } else if (message_is_pending(vars->text) == 0) {
                vars->text = -1;
            }
        } else {
            vars->text = -1;
        }
    }
    if (speaking) {
        moby->color = color_mix(0xFFFFFFFF, 0x80404040, pulse(15));
        callback_list_append(D_00222A98, moby_draw_glow_marker, moby);
    } else {
        moby->color = color_mix(0x80808080, 0x80404040, pulse(120));
    }
    if (vars->f689 != 0) {
        spawn_spark_trails(moby, 0.5f);
        if ((game_frame_count & 0x3F) == (((s32)moby >> 8) & 0x3F) && rand_below(4)) {
            spawn_scaled_spark_burst(moby, rand_range(0.25f, 0.75f));
        }
        if (moby->flags & 4) {
            Health *own = moby_get_damage_vars(moby);

            if (own != 0) {
                own->f2A = 0;
                own->most = 100;
                own->now = own->most;
            }
            moby_damage_queue_hit_default_direction(moby, 1000.0f, 0, 0x800, current_hero->pos);
        }
    }
    return 1;
}
