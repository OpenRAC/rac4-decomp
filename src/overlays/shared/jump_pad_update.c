/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x80];
    vu0_q push;
    vu0_q velocity;
    u8 pad150[0x120];
    vu0_q ahead;
    u8 pad280[0x6C];
    struct Moby *floor;
    u8 pad2F0[0x80];
    s32 state_frames;
    u8 pad374[0x2258];
    s32 state;
    u8 pad25D0[0x9D];
    u8 local;
    u8 pad266E[0x7DA];
    f32 height;
    f32 gravity;
} Player;

typedef struct {
    f32 x, y, z, w;
} Vec;

typedef struct {
    f32 height;
    s32 off;
    s32 group;
    s32 delay;
    s32 timer;
    f32 phase;
    s32 target_id;
    s32 active;
    f32 spark_height[4];
    f32 spark_phase[4];
    f32 spark_rate[4];
    Vec way[10];
    Vec target[10];
    u8 turn[10];
    u8 pad19A[2];
    Player *flying[10];
    f32 slow[10];
} Vars;

typedef struct Moby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x10];
    u8 visible;
    u16 distance;
    u16 flags;
    u8 pad36[0x2A];
    s32 color;
    u8 f64;
    u8 f65;
    u8 pad66[8];
    s16 sound;
    u8 pad70[0x3C];
    Vars *vars;
    u8 padB0[2];
    s16 id;
    u8 padB4[0xA];
    u8 entered;
    u8 padBF[0x21];
    vu0_q up;
} Moby;

typedef struct {
    u8 pad0[0x10];
    u8 playing;
    u8 pad11[0xB];
    Moby *moby;
} Sound;

extern s32 game_state, multiplayer_match_mode[1], coop_campaign_active;
f32 jump_pad_spark_rate_range[2] = {1.5f, 2.0f};
f32 jump_pad_spark_height_range[2] = {3.0f, 4.0f};
s32 jump_pad_pulse_colors[2] = {0x80505050, 0x80C0C0C0};
f32 jump_pad_pulse_degrees_per_second = 240.0f;
extern f32 jump_pad_landing_scatter_radii[2];
extern s32 D_00222A98;
extern f32 jump_pad_turn_angles[];
extern Player *hero_pointers[];
extern f32 rand_range(f32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_delete(Moby *);
extern Sound *sound_from_handle(s16);
extern void sound_stop_handle(s16);
extern s32 sound_play_moby(s32, s32, Moby *);
extern s32 timer_tick(s32 *);
extern f32 angle_add(f32, f32);
extern f32 math_sin(f32);
extern s32 color_mix(s32, s32, f32);
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern s32 message_request_once(s32, s32, s32);
extern s32 camera_scene_is_running(s32);
extern s32 camera_scene_is_showing(s32);
extern s32 camera_scene_chain_is_done(s32);
extern void rising_sparks_update(Moby *);
extern void rising_sparks_draw_glows(Moby *);
extern void launch_pad_get_target_position(Moby *, vu0_q *);

/* Says once whether the moby has just come into its state. */
static inline s32 just_entered(Moby *moby) {
    s32 first = !(moby->entered & 1);

    if (first) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

/* Whether the moby's own sound still plays. */
static inline s32 sounds(Moby *moby) {
    s32 on = 0;
    Sound *sound = sound_from_handle(moby->sound);

    if (sound && moby == sound->moby) {
        if (sound->playing) {
            on = 1;
        }
    }
    return on;
}

/* Lets the colour of the pad swing between its two values. */
static inline void pulse(Moby *moby, Vars *vars) {
    f32 wave;

    vars->phase = angle_add(vars->phase, jump_pad_pulse_degrees_per_second * 0.017453292f * 0.016666668f);
    wave = math_sin(vars->phase);
    wave *= wave;
    wave *= wave;
    moby->color = color_mix(jump_pad_pulse_colors[0], jump_pad_pulse_colors[1], wave * wave);
}

/* Draws the pad's sparks now and its glow later in the frame. */
static inline void draw(Moby *moby) {
    rising_sparks_update(moby);
    callback_list_append(&D_00222A98, rising_sparks_draw_glows, moby);
}

/* The length of a vector on the ground plane. */
static inline f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* The distance of two places on the ground plane. */
static inline f32 flat_distance(vu0_q b, vu0_q a) {
    return flat_length(vu0_sub_xyz(a, b));
}

/* The dot product of two vectors. */
static inline f32 dot(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(sum[0]);
}

/* How far a target lies before a place, seen along a way on the ground plane. */
static inline f32 ahead_of(vu0_q place, vu0_q target, vu0_q way) {
    vu0_q rest = vu0_sub_xyz(target, place);

    rest = vu0_set_z(rest, vu0_const_x(0));
    return dot(rest, way);
}

/* Gives a vector a length on the ground plane. */
static inline void flat_resize(vu0_q *v, f32 length) {
    *v = vu0_resize_xy(v, length);
}

/* Points a way on the ground plane from a place to a target and gives it a length. */
static inline void put_way(vu0_q *to, vu0_q from, vu0_q target, f32 length) {
    vu0_q way = vu0_set_z(vu0_sub_xyz(target, from), vu0_const_x(0));

    *to = vu0_resize_copy_xy_mul(way, length);
}

/* How hard a throw must slow down to end at its target. */
static inline f32 braking(f32 gravity, f32 way, f32 share, f32 height) {
    return gravity * way * share / height;
}

/* The point of a circle at an angle. */
static inline vu0_q on_circle(f32 angle, f32 radius) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    return vu0_pack(vu0_pair_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const(0, 0));
}

/* Whether the pad shows itself to this player: he looks at it, or it is a game over the net. */
static inline s32 shown_to(Moby *moby, Vars *vars, Player *player, s32 drawn) {
    s32 show = 0;

    if ((!drawn && multiplayer_match_mode[0] != 1 && vars->off == 0 && dot(moby->up, player->ahead) < -0.6f) ||
        (multiplayer_match_mode[0] == 1 && moby->visible)) {
        show = 1;
    }
    return show;
}

/* Updates a pad that throws the players who jump on it to its target: waiting, switched off, about to open, open.
 * offset is read before it is set, as on the disc: only its w is left, and vu0_add_xyz does not use it. */
void jump_pad_update(Moby *moby) {
    Vars *vars = moby->vars;

    if (game_state == 2) {
        return;
    }
    switch (moby->state) {
    case 0: {
        s32 i, j;

        moby->distance = 0xFF;
        moby->flags |= 0x100;
        if (multiplayer_match_mode[0] == 1) {
            moby->f64 = 20;
            moby->f65 = 40;
        }
        if (vars->off) {
            vars->height = 0.0f;
        }
        for (i = 0; i < 4; i++) {
            vars->spark_phase[i] = i * 0.25f;
            vars->spark_rate[i] = rand_range(jump_pad_spark_rate_range[0], jump_pad_spark_rate_range[1]) * 0.016666668f;
            vars->spark_height[i] = rand_range(jump_pad_spark_height_range[0], jump_pad_spark_height_range[1]);
        }
        for (j = 0; j < 10; j++) {
            vars->turn[j] = (moby->id + j) % 8;
            vars->flying[j] = NULL;
        }
        if (vars->off) {
            moby_set_state(moby, 1, -1);
        } else {
            moby_set_state(moby, 3, -1);
        }
        if (vars->active && (multiplayer_match_mode[0] != 0 || coop_campaign_active != 1)) {
            moby_delete(moby);
        }
        break;
    }
    case 1:
        if (just_entered(moby)) {
            vars->height = 0.0f;
        }
        if (sounds(moby)) {
            sound_stop_handle(moby->sound);
            moby->sound = -1;
        }
        moby->color = 0x800F0F0F;
        break;
    case 2:
        if (just_entered(moby)) {
            vars->timer = (s32)(vars->delay * 60.0f);
        }
        if (camera_scene_is_showing(vars->group) && timer_tick(&vars->timer)) {
            if (!sounds(moby)) {
                moby->sound = sound_play_moby(0, 4, moby);
            }
            if (moby->visible) {
                pulse(moby, vars);
                draw(moby);
            }
        } else if (camera_scene_chain_is_done(vars->group)) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3: {
        s32 drawn;
        s32 i;
        Player *player;

        if (!sounds(moby)) {
            moby->sound = sound_play_moby(0, 4, moby);
        }
        drawn = 0;
        for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
            if (player) {
                if (vars->flying[i] == player) {
                    if (player->state == 0x83) {
                        f32 speed = flat_length(*(vu0_q *)&vars->way[i]);
                        f32 far = flat_distance(*(vu0_q *)&vars->target[i], player->position);

                        if (far < 0.5f) {
                            speed = 0.0f;
                        } else if (speed != 0.0f && ahead_of(player->position, *(vu0_q *)&vars->target[i], *(vu0_q *)&vars->way[i]) < 0.0f) {
                            speed = 0.0f;
                        }
                        speed -= vars->slow[i];
                        flat_resize((vu0_q *)&vars->way[i], speed);
                        player->push = vu0_resize_xy(&player->push, 0.0f);
                        player->velocity = *(vu0_q *)&vars->way[i];
                        player->velocity = vu0_set_w(player->velocity, vu0_w_bits(0));
                    } else {
                        vars->flying[i] = NULL;
                    }
                } else if (player->floor == moby) {
                    if (vars->target_id != -1) {
                        launch_pad_get_target_position(moby, (vu0_q *)&vars->target[i]);
                        player->height = vu0_load_f(&vars->target[i].z) - vu0_lane_z(player->position) + 6.0f;
                    } else {
                        player->height = vars->height;
                    }
                    if (multiplayer_match_mode[0] == 1 && player->local) {
                        message_request_once(0x29A3, 0x31A, 2);
                    }
                    if (player->state == 0x83 && player->state_frames == 1) {
                        sound_play_moby(1, 0, moby);
                        if (vars->target_id != -1) {
                            f32 radius, slow, angle, far;
                            vu0_q offset;
                            vu0_q *to;

                            if (++vars->turn[i] >= 12) {
                                vars->turn[i] = 0;
                            }
                            angle = jump_pad_turn_angles[vars->turn[i]];
                            radius = jump_pad_landing_scatter_radii[vars->turn[i] & 3];
                            offset = vu0_set_xyz(offset, on_circle(angle, radius));
                            *(vu0_q *)&vars->target[i] = vu0_add_xyz(*(vu0_q *)&vars->target[i], offset);
                            far = flat_distance(*(vu0_q *)&vars->target[i], player->position);
                            slow = braking(player->gravity * 0.00027777778f, far, 0.5f, player->height);
                            to = (vu0_q *)&vars->way[i];
                            put_way(to, player->position, *(vu0_q *)&vars->target[i], sqrt_asm(2.0f * slow * far));
                            player->push = vu0_resize_xy(&player->push, 0.0f);
                            vars->slow[i] = slow;
                            vars->flying[i] = player;
                        }
                    }
                }
                if ((u8)shown_to(moby, vars, player, drawn)) {
                    drawn = 1;
                    draw(moby);
                }
            }
        }
        if (moby->visible) {
            pulse(moby, vars);
        }
        if (vars->group != -1 && camera_scene_is_running(vars->group)) {
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    }
}
