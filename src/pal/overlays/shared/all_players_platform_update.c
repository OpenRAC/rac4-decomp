/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    u8 f10;
} Sequence;

typedef struct {
    f32 angle;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 f31;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x40 - 0x36];
    Sequence *anim_sequence;
    f32 anim_frame;
    f32 anim_speed;
    u8 pad4C[0x54 - 0x4C];
    u8 anim;
    u8 anim_flags;
    u8 pad56[0x60 - 0x56];
    s32 color;
    u8 pad64[0x6A - 0x64];
    u16 state_frames;
    u8 pad6C[0x70 - 0x6C];
    f32 scale;
    u16 f74;
    u8 pad76[0xAC - 0x76];
    Vars *vars;
} Moby;

typedef struct Player Player;

typedef struct {
    u8 pad00[0x4C];
    s32 (*f4C)(Player *);
} HeroVtable;

typedef struct {
    u8 pad000[0x1A4];
    s32 buttons;
} Pad;

struct Player {
    u8 pad00[0x14];
    HeroVtable *methods;
    u8 pad18[0xA0 - 0x18];
    vu0_q position;
    u8 padB0[0x2EC - 0xB0];
    Moby *f2EC;
    u8 pad2F0[0x25CC - 0x2F0];
    s32 state;
    u8 pad25D0[0x2E20 - 0x25D0];
    f32 health;
    u8 pad2E24[0x2F00 - 0x2E24];
    Pad *pad;
    u8 pad2F04[0x2F50 - 0x2F04];
    s32 last_vehicle_frame;
};

typedef struct {
    s32 f00;
    u8 pad04[0x18];
} PromptSlot;

extern s32 func_L00_005A1078(void);
extern void func_L01_005DC070(Moby *, s32, s32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void func_00474368(Moby *, s32, s32);
extern f32 angle_add_pal(f32, f32);
extern f32 math_sin(f32);
extern s32 color_mix_pal(s32, s32, f32);
extern s32 hero_vehicle_is_wrecked(Player *);
extern s32 game_is_challenge_mode(void);
extern void message_request_once_pal(s32, s32, s32);
extern s32 prompt_claim_pal(s32, s32, s32);
extern void func_L01_00516AA8(Moby *, s32, Player *);

extern s32 game_state;
extern s32 game_frame_count;
extern s32 current_level;
extern s32 D_0021E724;
extern Player *hero_pointers_pal[];
extern PromptSlot player_prompt_slots[];
s32 all_players_platform_pulse_colors[2] = {0x80606060, 0x80C0C0C0};
f32 D_L01_00222860 = 180.0f;

/* The square of the distance from b to a on the ground plane. */
static __inline__ f32 distance_squared(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b)));
    return vu0_read_x(sum[0]);
}

/* Whether the player is on the platform: within 8 of its middle and at its height. */
static __inline__ s32 within(Moby *moby, Player *player) {
    s32 on = 0;

    if (distance_squared(moby->position, player->position) < 64.0f &&
        fabs_asm(vec_z(moby->position) - vu0_lane_z(player->position)) < 2.0f)
        on = 1;
    return on;
}

/* Whether the player is on the platform: within 8 of its middle and at its height, as a byte. */
static __inline__ s8 is_on(Moby *moby, Player *player) {
    return within(moby, player);
}

/* Whether the player stands close to the platform and can use it. */
static __inline__ s32 is_near(Moby *moby, Player *player) {
    u8 close = 0;

    if (distance_squared(moby->position, player->position) < 16.0f && player->state != 0x31)
        close = game_frame_count - player->last_vehicle_frame >= 21;
    return close;
}

/* Keeps a value between two others. */
static __inline__ f32 clamp(f32 v, f32 low, f32 high) {
    v = v > high ? high : v;
    return v < low ? low : v;
}

/* Starts an animation unless it is the one that plays. */
static __inline__ void set_anim(Moby *moby, u8 anim, s32 blend) {
    if (moby->anim != anim)
        moby_set_anim(moby, anim, blend, 0.0f);
}

/* Turns the angle by speed and gives the platform a colour that swings with it. */
static __inline__ void pulse(Moby *moby, Vars *vars, f32 speed) {
    f32 wave;

    speed *= 0.017453292f;
    vars->angle = angle_add_pal(vars->angle, speed * 0.020000001f);
    wave = math_sin(vars->angle);
    wave *= wave;
    moby->color = color_mix_pal(all_players_platform_pulse_colors[0], all_players_platform_pulse_colors[1], wave * wave);
}

/* Updates a platform that starts something once all the players stand on it: its animation, colour, prompt and pulse. */
void all_players_platform_update(Moby *moby) {
    Vars *vars = moby->vars;
    s32 active;
    s32 all;
    s32 i;
    Player *player;

    if (func_L00_005A1078() != 0 || game_state == 2 || D_0021E724 == 2)
        return;
    active = 0;
    func_L01_005DC070(moby, 14, -1);
    switch (moby->state) {
    case 0:
        moby->f30 = 0xFF;
        moby->scale = 0.105640002f;
        vars->angle = 0.0f;
        moby->flags |= 0x800;
        set_anim(moby, 0, 0);
        func_00474368(moby, 1, -1);
        break;
    case 1: {
        Player *target;
        s32 j;

        if (moby->anim == 1 || moby->anim == 2) {
            set_anim(moby, 3, 4);
            moby->anim_flags |= 0x10;
        } else if (moby->anim == 3 && (moby->anim_flags & 2)) {
            set_anim(moby, 0, 0);
        }
        if ((game_frame_count & 3) == (((s32)moby >> 8) & 3)) {
            for (j = 0, target = hero_pointers_pal[0]; j < 10; j++, target = hero_pointers_pal[j]) {
                if (target != 0 && (u8)within(moby, target))
                    func_00474368(moby, 2, -1);
            }
        }
        if (moby->f31 != 0)
            pulse(moby, vars, D_L01_00222860);
        break;
    }
    case 2: {
        s32 phase;
        s32 any = 0;
        s32 pulsed = 0;
        s32 held = 0;

        all = 1;
        for (i = 0, player = hero_pointers_pal[0]; i < 10; i++, player = hero_pointers_pal[i]) {
            if (player == 0)
                continue;
            if (player->health <= 0.0f || player->state == 0x39 || player->state == 0x68 || player->state == 0x6A ||
                player->state == 0x76 || player->state == 0x7A || player->state == 0x7B || player->state == 0x7E ||
                player->state == 0x7F || player->state == 0x94 || player->state == 0x99 || hero_vehicle_is_wrecked(player)) {
                all = 0;
            } else {
                if (player->f2EC == moby)
                    held = 1;
                if (is_on(moby, player))
                    any = 1;
            }
        }
        if (game_is_challenge_mode()) {
            if (current_level != 1)
                message_request_once_pal(0x297C, 0x2F3, 2);
            message_request_once_pal(0x2970, 0x2E7, 2);
        }
        if (held) {
            if (moby->anim == 3 && (moby->anim_flags & 2)) {
                set_anim(moby, 0, 0);
            } else if (moby->anim == 1 || (moby->anim == 2 && (moby->anim_flags & 2))) {
                set_anim(moby, 3, 4);
                moby->anim_flags |= 0x10;
            } else if (moby->anim == 2) {
                active = 1;
            }
        } else if (moby->anim == 0 || moby->anim == 3) {
            set_anim(moby, 1, 4);
            moby->anim_flags |= 0x10;
        } else if (moby->anim == 1 && (moby->anim_flags & 2)) {
            set_anim(moby, 2, 0);
        }
        phase = (moby->state_frames - 1) % 200 / 33 + 1;
        if (phase >= 5)
            phase = 8 - phase;
        moby->f74 = 1 << phase;
        if (all && any) {
            for (i = 0, player = hero_pointers_pal[0]; i < 10; i++, player = hero_pointers_pal[i]) {
                if (player == 0)
                    continue;
                if ((u8)is_near(moby, player)) {
                    prompt_claim_pal(player->methods->f4C(player), 1, 0x856);
                    if (player_prompt_slots[player->methods->f4C(player)].f00 == 1 && (player->pad->buttons & 0x10)) {
                        func_L01_00516AA8(moby, i, player);
                        func_00474368(moby, 1, -1);
                    }
                    if (moby->f31 != 0) {
                        moby->color = all_players_platform_pulse_colors[1];
                        pulsed = 1;
                    }
                } else if (moby->f31 != 0 && !pulsed) {
                    pulsed = 1;
                    pulse(moby, vars, D_L01_00222860 * 1.5f);
                }
            }
        }
        if (!any && moby->anim == 2 && (moby->anim_flags & 2))
            func_00474368(moby, 1, -1);
        break;
    }
    }
    if (active) {
        f32 half = (moby->anim_sequence->f10 >> 1) - 3;

        if (moby->anim_frame < half)
            moby->anim_speed -= 0.8f;
        else
            moby->anim_speed += 0.8f;
        moby->anim_speed = clamp(moby->anim_speed, -20.0f, 20.0f);
    } else {
        moby->anim_speed = 1.0f;
    }
    moby->state_frames++;
}
