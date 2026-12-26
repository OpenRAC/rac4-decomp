/* cflags: @divpad -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Player {
    u8 pad0[0x25CC];
    s32 kind;
    u8 pad25D0[0x9D];
    u8 enabled;
    u8 pad266E[0x8A2];
    s32 value;
    s32 selector;
} Player;

typedef struct Vars {
    f32 position;
    s32 slot;
    u8 pad8[0x1C];
    f32 turnSpeed;
    f32 push;
    f32 left;
    s32 player;
    u8 pad34[4];
    f32 height;
    f32 speed;
    s16 sound;
} Vars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x10];
    u8 f31;
    u8 pad32[0x7A];
    Vars *vars;
    u8 padB0[0xE];
    u8 flags;
    u8 padBF[0x39];
    f32 yaw;
} Moby;

typedef struct Slots {
    u8 pad0[0x59E];
    u8 group[10];
} Slots;

extern s32 game_frame_count;
extern s32 is_multiplayer;
extern Player *hero_list_full[];
extern Slots match_player_stats;

extern f32 math_sin(f32);
extern f32 angle_add_pal(f32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern f32 angle_approach_accel_pal(f32 *, f32, f32 *, f32, f32, f32, s32);
extern f32 angle_wrap(f32);
extern void sound_stop_handle(s32);
extern s32 sound_play_class_on_moby_pal(s32, s32, Moby *, s32);
extern f32 net_contexts_release_forward(f32);
extern void autoaim_table_add_moby(Moby *, s32);
extern s32 sound_voice_is_active(s32, Moby *);
extern s32 turret_slot_find_free(void);
extern void capture_point_update_colors(Moby *);
extern f32 capture_point_get_team_sign(s32);
extern void tower_balance_send_event(Moby *, s32, s32, f32);

/* A number kept between 0 and 1. */
static __inline__ f32 clamped(f32 x) {
    x = x < 1.0f ? x : 1.0f;
    return x > 0.0f ? x : 0.0f;
}

/* Starts one of the platform's sounds in place of the one that plays. */
static __inline__ void change_sound(Moby *moby, Vars *vars, s32 kind) {
    if (!sound_voice_is_active(kind, moby)) {
        if (vars->sound != -1) {
            sound_stop_handle(vars->sound);
        }
        vars->sound = sound_play_class_on_moby_pal(kind, 4, moby, 0x253A);
    }
}

/* Stops the sound of the platform. */
static __inline__ void stop_sound(Vars *vars) {
    if (vars->sound != -1) {
        sound_stop_handle(vars->sound);
    }
    vars->sound = -1;
}

/* Moves the balance of the tower toward the side that holds it, turns and lifts the platform with it and picks its sound. */
void tower_balance_update(Moby *moby) {
    Vars *vars = moby->vars;
    Player *player;
    s32 id;
    f32 goal;
    f32 step;
    f32 part;
    f32 side;
    f32 turn;
    f32 speed;
    f32 height;
    f32 sway;
    f32 period = 20.0f;

    if (is_multiplayer == 1 && moby->state == 0) {
        moby->f31 = 1;
        moby->flags &= 0xE7;
        vars->sound = -1;
        id = turret_slot_find_free();
        if (id >= 0) {
            autoaim_table_add_moby(moby, id);
        }
        vars->slot = 10;
        vars->player = -1;
        vars->position = 0.0f;
        vars->speed = 0.0f;
        vars->left = 0.0f;
        moby->state++;
    }
    if (vars->player >= 0) {
        Player *other = hero_list_full[vars->player];

        if (other != NULL) {
            if (other->kind == 155) { /* FAKEMATCH: nothing reads what the arms set, so flow deletes them; the disc keeps only their compare, with no branch behind it. */
                id = other->value;
            } else if (other != (Player *)vars) { /* FAKEMATCH: always true, leaves no code: a read of other behind the load of its kind, else local-alloc gives both one register. */
                id = other->selector;
            }
        }
    }
    player = vars->player >= 0 ? hero_list_full[vars->player] : NULL;
    if (player != NULL && player->enabled && __builtin_fabsf(vars->push) >= 0.12f) {
        tower_balance_send_event(moby, player->selector, player->value, vars->push);
        vars->push = 0.0f;
    }
    goal = capture_point_get_team_sign(vars->slot);
    if (vars->position != goal) {
        f32 way = vars->position <= goal ? 1.0f : -1.0f;
        f32 factor = vars->slot != 10 && match_player_stats.group[vars->slot] == 3 ? 0.5f : 1.0f;
        f32 rate = 0.005f;

        vars->position += way * rate * factor;

        if (goal == 0.0f && __builtin_fabsf(vars->position) < factor * rate) {
            vars->position = 0.0f;
        }
    }
    step = vars->left * 0.01f;
    if (step < __builtin_fabsf(vars->speed)) {
        if (vars->speed > 0.0f) {
            vars->speed -= step;
            vars->position += step;
        } else {
            vars->speed += step;
            vars->position -= step;
        }
    } else {
        vars->position += vars->speed;
        vars->speed = 0.0f;
        vars->left = 0.0f;
    }
    if (vars->position > 1.0f) {
        vars->position = 1.0f;
    } else if (vars->position < -1.0f) {
        vars->position = -1.0f;
    }
    part = __builtin_fabsf(vars->position);
    if (part == 1.0f) {
        change_sound(moby, vars, 2);
    } else if (__builtin_fabsf(vars->turnSpeed) > 0.01f) {
        change_sound(moby, vars, 0);
    } else if (vars->position == 0.0f) {
        stop_sound(vars);
    } else {
        change_sound(moby, vars, 1);
    }
    side = vars->position > 0.0f ? 1.0f : -1.0f;
    turn = angle_add_pal(moby->yaw, side * 50.265484f);
    speed = lerp_float_pal(0.0f, 1440.0f, part) * 0.017453292f;
    angle_approach_accel_pal(&moby->yaw, turn, &vars->turnSpeed, 0.010053097f, 0.010053097f, speed * 0.020000001f, 2);
    capture_point_update_colors(moby);
    if (part > 0.25f) {
        height = vars->height + net_contexts_release_forward(clamped((part - 0.25f) * 2.0f));
        moby->pos = vu0_set_z(moby->pos, vu0_float_x(height));
    } else {
        moby->pos = vu0_set_z(moby->pos, vu0_load_x(vars->height));
    }
    sway = net_contexts_release_forward(part) * 0.9f + 0.1f;
    height = math_sin(angle_wrap(game_frame_count / period));
    moby->pos = vu0_set_z(moby->pos, vu0_float_x(vec_z(moby->pos) + height * sway * 0.1f));
}
