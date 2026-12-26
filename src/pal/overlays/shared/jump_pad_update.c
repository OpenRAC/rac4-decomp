/* cflags: @divpad -G16 -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0xA0];
    vu0_q pos;
    u8 pad0B0[0x130 - 0xB0];
    vu0_q velocity;
    vu0_q push;
    u8 pad150[0x270 - 0x150];
    vu0_q up;
    u8 pad280[0x2EC - 0x280];
    void *ground;
    u8 pad2F0[0x370 - 0x2F0];
    s32 stateTime;
    u8 pad374[0x25CC - 0x374];
    s32 state;
    u8 pad25D0[0x266D - 0x25D0];
    u8 local;
    u8 pad266E[0x2E48 - 0x266E];
    f32 jumpHeight;
    f32 gravity;
} Hero;

typedef struct {
    f32 height;
    s32 waits;
    s32 group;
    s32 delay;
    s32 timer;
    f32 phase;
    s32 target;
    s32 unk1C;
    f32 sparkHeight[4];
    f32 sparkPhase[4];
    f32 sparkRate[4];
    f32 step[10][4];
    f32 goal[10][4];
    u8 place[10];
    u8 pad19A[2];
    Hero *heroes[10];
    f32 slow[10];
} Vars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0x31 - 0x21];
    u8 visible;
    u16 range;
    u16 mode;
    u8 pad36[0x60 - 0x36];
    s32 color;
    u8 unk64;
    u8 unk65;
    u8 pad66[0x6E - 0x66];
    s16 sound;
    u8 pad70[0xAC - 0x70];
    Vars *vars;
    u8 padB0[2];
    s16 id;
    u8 padB4[0xBE - 0xB4];
    u8 flags;
    u8 padBF;
    vu0_q axes[3];
} Moby;

typedef struct {
    u8 pad00[0x10];
    u8 playing;
    u8 pad11[0x1C - 0x11];
    void *owner;
} Sound;

extern s32 game_state;
extern s32 multiplayer_match_mode;
extern s32 D_0021EE58;
extern Hero *hero_pointers[];
extern s32 D_00222B98;
extern f32 jump_pad_spark_rate_range[2];
extern f32 jump_pad_spark_height_range[2];
s32 D_L01_00221EB0[2] = {0x80505050, 0x80C0C0C0};
extern f32 D_L01_00221EB8;
extern f32 jump_pad_landing_scatter_radii[4];
extern f32 jump_pad_turn_angles[12];

extern f32 rand_range_pal(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern void moby_delete_pal(Moby *);
extern Sound *sound_from_handle(s16);
extern void sound_stop_handle(s16);
extern s32 camera_scene_is_showing(s32);
extern s32 timer_tick_pal(s32 *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern f32 angle_add_pal(f32, f32);
extern f32 math_sin(f32);
extern s32 color_mix_pal(s32, s32, f32);
extern void rising_sparks_update(Moby *);
extern void rising_sparks_draw_glows(void);
extern void callback_list_append_pal(void *, void (*)(void), Moby *);
extern s32 camera_scene_chain_is_done(s32);
extern void launch_pad_get_target_position(Moby *, vu0_q *);
extern void message_request_once_pal(s32, s32, s32);
extern s32 camera_scene_is_running(s32);

/* True the first time it is asked in a state. */
static __inline__ s32 entered(Moby *moby) {
    if ((moby->flags ^ 1) & 1) {
        moby->flags |= 1;
        return 1;
    }
    return 0;
}

/* Whether the object's own sound still plays. */
static __inline__ s32 sounding(Moby *moby) {
    s32 playing = 0;
    Sound *sound = sound_from_handle(moby->sound);

    if (sound != 0 && moby == sound->owner) {
        if (sound->playing) {
            playing = 1;
        }
    }
    return playing;
}

/* Moves the pulse on and gives the object its colour. */
static __inline__ void pulse(Moby *moby, Vars *vars) {
    f32 glow;

    vars->phase = angle_add_pal(vars->phase, D_L01_00221EB8 * 0.017453292f * 0.020000001f);
    glow = math_sin(vars->phase);
    glow *= glow;
    glow *= glow;
    moby->color = color_mix_pal(D_L01_00221EB0[0], D_L01_00221EB0[1], glow * glow);
}

/* Draws the sparks and asks for the beam. */
static __inline__ void show(Moby *moby) {
    rising_sparks_update(moby);
    callback_list_append_pal(&D_00222B98, rising_sparks_draw_glows, moby);
}

/* The way from one place to another. */
static __inline__ vu0_q way_to(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

/* The length of a vector on the ground. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt_slot_x(vu0_sum_xy(vu0_mul(v, v)), saved);

    saved[1] = root;
    return vu0_read_x(saved[1]);
}

static __inline__ f32 dot_xyz(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* The vector (cos, sin, 0) of an angle times a length. */
static __inline__ vu0_q ahead(f32 angle, f32 length) {
    f32 pair[2];
    f32 s, c;
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    s = pair[0];
    c = pair[1];
    return vu0_join(vu0_quad_floats(c * length, s * length), vu0_pair_const(0, 0));
}

/* Whether the pad shows its sparks for a hero. */
static __inline__ s32 shows(Moby *moby, Vars *vars, Hero *hero, s32 shown) {
    s32 result = 0;

    if ((!shown && multiplayer_match_mode != 1 && vars->waits == 0 && dot_xyz(moby->axes[2], hero->up) < -0.6f)
        || (multiplayer_match_mode == 1 && moby->visible)) {
        result = 1;
    }
    return result;
}

static __inline__ void resize_to(vu0_q *out, vu0_q v, f32 length) {
    vu0_q r, sum;
    vu0_q saved[2];
    s32 bits, q;

    vu0_resize_copy_begin(v, length, vu0_sum_xy(vu0_mul(r, r)), r, sum, q);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xy %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xy %0, $vf0, $vf0" : "+j"(r));
    }
    *out = r;
}

/* Runs a jump pad: sets it up, waits until its group is free, and throws every hero on it to his own place. */
void jump_pad_update(Moby *moby) {
    Vars *vars = moby->vars;

    if (game_state == 2) {
        return;
    }
    switch (moby->state) {
    case 0: {
        s32 i, j;

        moby->range = 0xFF;
        *(u16 *)((u8 *)moby + 0x34) |= 0x100;
        if (multiplayer_match_mode == 1) {
            moby->unk64 = 0x14;
            moby->unk65 = 0x28;
        }
        if (vars->waits != 0) {
            vars->height = 0.0f;
        }
        for (i = 0; i < 4; i++) {
            vars->sparkPhase[i] = i * 0.25f;
            vars->sparkRate[i] = rand_range_pal(jump_pad_spark_rate_range[0], jump_pad_spark_rate_range[1]) * 0.020000001f;
            vars->sparkHeight[i] = rand_range_pal(jump_pad_spark_height_range[0], jump_pad_spark_height_range[1]);
        }
        for (j = 0; j < 10; j++) {
            vars->place[j] = (moby->id + j) % 8;
            vars->heroes[j] = 0;
        }
        if (vars->waits != 0) {
            func_00474368(moby, 1, -1);
        } else {
            func_00474368(moby, 3, -1);
        }
        if (vars->unk1C != 0 && (multiplayer_match_mode != 0 || D_0021EE58 != 1)) {
            moby_delete_pal(moby);
        }
        break;
    }
    case 1:
        if (entered(moby)) {
            vars->height = 0.0f;
        }
        if (sounding(moby)) {
            sound_stop_handle(moby->sound);
            moby->sound = -1;
        }
        moby->color = 0x800F0F0F;
        break;
    case 2:
        if (entered(moby)) {
            vars->timer = vars->delay * 50.0f;
        }
        if (camera_scene_is_showing(vars->group) && timer_tick_pal(&vars->timer)) {
            if (!sounding(moby)) {
                moby->sound = sound_play_moby_pal(0, 4, moby);
            }
            if (moby->visible) {
                pulse(moby, vars);
                show(moby);
            }
        } else if (camera_scene_chain_is_done(vars->group)) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 3: {
        s32 shown, i;
        Hero *hero;

        if (!sounding(moby)) {
            moby->sound = sound_play_moby_pal(0, 4, moby);
        }
        shown = 0;
        for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
            if (hero == 0) {
                continue;
            }
            if (vars->heroes[i] == hero) {
                if (hero->state == 0x83) {
                    f32 speed = length_xy(*(vu0_q *)vars->step[i]);
                    f32 limit = 0.5f;
                    f32 left = length_xy(way_to(*(vu0_q *)vars->goal[i], hero->pos));

                    if (left < limit) {
                        speed = 0.0f;
                    } else if (speed != 0.0f && dot_xyz(vu0_set_z(way_to(hero->pos, *(vu0_q *)vars->goal[i]), vu0_const_x(0)), *(vu0_q *)vars->step[i]) < 0.0f) {
                        speed = 0.0f;
                    }
                    speed -= vars->slow[i];
                    resize_to((vu0_q *)vars->step[i], *(vu0_q *)vars->step[i], speed);
                    hero->velocity = vu0_resize_copy_xy(hero->velocity, 0.0f);
                    hero->push = *(vu0_q *)vars->step[i];
                    hero->push = vu0_set_w(hero->push, vu0_w_bits(0));
                } else {
                    vars->heroes[i] = 0;
                }
            } else if (hero->ground == moby) {
                if (vars->target != -1) {
                    launch_pad_get_target_position(moby, (vu0_q *)vars->goal[i]);
                    hero->jumpHeight = vu0_lane_z(*(vu0_q *)vars->goal[i]) - vu0_lane_z(hero->pos) + 6.0f;
                } else {
                    hero->jumpHeight = vars->height;
                }
                if (multiplayer_match_mode == 1 && hero->local) {
                    message_request_once_pal(0x29A3, 0x31A, 2);
                }
                if (hero->state == 0x83 && hero->stateTime == 1) {
                    sound_play_moby_pal(1, 0, moby);
                    if (vars->target != -1) {
                        vu0_q offset, way;
                        vu0_q *step;
                        f32 left, slow;

                        vars->place[i]++;
                        if (vars->place[i] >= 12) {
                            vars->place[i] = 0;
                        }
                        offset = vu0_set_xyz(offset, ahead(jump_pad_turn_angles[vars->place[i]], jump_pad_landing_scatter_radii[vars->place[i] & 3]));
                        *(vu0_q *)vars->goal[i] = vu0_add_xyz(*(vu0_q *)vars->goal[i], offset);
                        left = length_xy(way_to(*(vu0_q *)vars->goal[i], hero->pos));
                        slow = hero->gravity * 0.00040000002f * left * 0.5f / hero->jumpHeight;
                        step = (vu0_q *)vars->step[i];
                        way = vu0_set_z(way_to(hero->pos, *(vu0_q *)vars->goal[i]), vu0_const_x(0));
                        resize_to(step, way, sqrt_asm(2.0f * slow * left));
                        hero->velocity = vu0_resize_copy_xy(hero->velocity, 0.0f);
                        vars->slow[i] = slow;
                        vars->heroes[i] = hero;
                    }
                }
            }
            if ((u8)shows(moby, vars, hero, shown)) {
                shown = 1;
                show(moby);
            }
        }
        if (moby->visible) {
            pulse(moby, vars);
        }
        if (vars->group != -1 && camera_scene_is_running(vars->group)) {
            func_00474368(moby, 2, -1);
        }
        break;
    }
    }
}
