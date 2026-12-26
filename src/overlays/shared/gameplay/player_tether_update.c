/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u32 from;
    u32 to;
    u8 f8;
    s32 fC;
    u8 pad10[0x40 - 0x10];
} TetherBeam;

typedef struct {
    TetherBeam beams[2];
} Row;

typedef struct {
    f32 length;
    s32 seconds;
    s32 volume;
    s32 inside_is_wrong;
    s32 done;
    s32 count;
    s32 timer;
    u8 pad1C[0x20 - 0x1C];
    Row rows[2];
} Vars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[0x67 - 0x31];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 kind;
} Moby;

typedef struct {
    u8 pad0[0x2B0];
    Moby *moby;
    u8 pad2B4[0x2C8 - 0x2B4];
    s32 detonate_time;
    u8 pad2CC[0x2E8 - 0x2CC];
    s32 f2E8;
} Vehicle;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x41E - 0xB0];
    s16 explode_timer;
    u8 pad420[0x25CC - 0x420];
    s32 state;
    s32 substate;
    s32 state_type;
    u8 pad25D8[0x2E20 - 0x25D8];
    f32 health;
    u8 pad2E24[0x2EF4 - 0x2E24];
    Vehicle *vehicle;
} Player;

typedef struct {
    u8 pad0[0x86];
    s16 kind;
} Source;

typedef struct {
    u8 pad0[0x50];
    Source *source;
    u8 pad54[0x470 - 0x54];
} View;

typedef struct {
    u8 pad0[0x3C];
    f32 f3C;
} RibbonStyle;

extern u16 player_tether_hint_record[];
extern s32 game_state;
extern s32 game_frame_count;
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern s32 challenge_result;
extern u8 D_00221C60;
extern s32 draw_callbacks;
extern s32 draw_camera;
extern View cameras[];
extern Player *hero_pointers[];
extern RibbonStyle player_tether_ribbon_style;

extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern void effect_pieces_randomize_motion(void *, void *, s32, void *, s32);
extern s32 timer_tick(s32 *);
extern s32 color_mix(s32, s32, f32);
extern s32 message_request(s16, s16, s16, s32, f32, f32, f32, f32);
extern void moby_delete(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern s32 area_contains_point(vu0_q, s32);
extern void sound_stop_by_index(s32, Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void hero_take_damage(Player *, f32);
extern s32 hero_vehicle_is_wrecked(Player *);
extern s32 func_L00_005A00F8(void);
extern void player_tether_draw_countdown(Moby *, Player *, Player *);
extern void player_tether_draw(Moby *);
extern s32 sound_voice_is_active(s32, Moby *);

static __inline__ s32 is_later(s32 time, s32 limit) {
    return limit < time;
}

/* Clears the count of the tether and starts its time again. */
static __inline__ void restart(Vars *vars) {
    vars->count = -1;
    vars->timer = (s32)((f32)vars->seconds * 60.0f);
}

/* True when a player is on the wrong side of the volume. */
static __inline__ s32 is_astray(Vars *vars, Player *player) {
    s32 astray = 0;

    if ((vars->inside_is_wrong != 0 && area_contains_point(player->pos, vars->volume) != 0) ||
        (vars->inside_is_wrong == 0 && area_contains_point(player->pos, vars->volume) == 0)) {
        astray = 1;
    }
    return astray;
}

/* True in the states in which a player hangs or swings. */
static __inline__ s32 is_hanging(Player *player) {
    s32 hanging = 0;

    if (player->state_type == 15 || player->state == 0x27 || player->state == 0x28 || player->state == 0x29 || player->state == 0x2A ||
        player->state == 0x3E || player->state == 0x3F) {
        hanging = 1;
    }
    return hanging;
}

/* The distance between two points on the ground. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(b, a))), saved));
}

/* True when the two players are further apart than the tether allows, twice as far in a vehicle. */
static __inline__ s32 is_torn(Player **players, f32 limit, s32 driving) {
    f32 distance = distance_xy(players[1]->pos, players[0]->pos);

    if (driving) {
        return limit + limit < distance;
    }
    return limit < distance;
}

/* The tether's data moved on by whole beams, so that its first beam is beam j of a row. */
static __inline__ Vars *beam_at(Vars *vars, s32 row, s32 j) {
    return (Vars *)(row * sizeof(Row) + (u32)vars + j * sizeof(TetherBeam));
}

/* A count of ticks in seconds. */
static __inline__ f32 seconds_of(s32 timer) {
    return (f32)timer / 60.0f;
}

/* Updates the tether between two players: when they stay too far apart until its time is up, it kills them. */
void player_tether_update(Moby *moby) {
    Vars *vars;
    Player *players[2];
    Player *player;
    s32 tied, driving, i;

    if (multiplayer_match_mode != 0 || coop_campaign_active != 1) {
        moby_delete(moby);
        return;
    }
    vars = moby->vars;
    if (moby->state == 0) {
        s32 row, j;

        moby->f30 = 0xFF;
        restart(vars);
        for (row = 0; row < 2; row++) {
            effect_pieces_randomize_motion(&draw_camera, &vars->rows[row], 2, &player_tether_ribbon_style, 1);
            for (j = 0; j < 2; j++) {
                Vars *at = beam_at(vars, row, j);

                at->rows[0].beams[0].f8 = 0;
                at->rows[0].beams[0].fC = 0;
            }
        }
        moby_set_state(moby, 1, -1);
    }
    tied = is_later(game_frame_count, 4);
    driving = 0;
    for (i = 0, player = hero_pointers[0]; i < 10; i++, player = hero_pointers[i]) {
        if (player != 0) {
            players[i] = player;
            if (vars->volume != -1) {
                if (is_astray(vars, player)) {
                    tied = 0;
                }
            }
            if (game_state == 1 || game_state == 2 || cameras[0].source->kind == 19 || func_L00_005A00F8()) {
                tied = 0;
            }
            if (player->health <= 0.0f || player->state == 0x39 || player->state == 0x68 || player->state == 0x6A ||
                player->state == 0x76 || player->state == 0x7A || player->state == 0x7B || player->state == 0x7E ||
                player->state == 0x7F || player->state == 0x94 || player->state == 0x99 || hero_vehicle_is_wrecked(player)) {
                tied = 0;
            }
            if (challenge_result != 0) {
                tied = 0;
            }
            if (player->vehicle != 0 && player->vehicle->moby != 0 && player->vehicle->moby->kind != 0x263E) {
                driving = 1;
            }
            if (is_hanging(player)) {
                tied = 0;
            }
        }
    }
    if (tied && (u8)is_torn(players, vars->length, driving)) {
        f32 left = seconds_of(vars->timer) / 10.0f;
        s32 row, j;

        for (row = 0; row < 2; row++) {
            for (j = 0; j < 2; j++) {
                Vars *at = beam_at(vars, row, j);

                at->rows[0].beams[0].from = color_mix(0x803030F0, 0x80F03030, left);
                at->rows[0].beams[0].to = color_mix(0x803030F0, 0x80F03030, left);
            }
        }
        player_tether_ribbon_style.f3C = (1.0f - left) * 0.07f;
        if (sound_voice_is_active(0, moby) == 0) {
            sound_play_moby(0, 4, moby);
        }
        if (timer_tick(&vars->timer)) {
            s32 slot, bit;

            for (slot = 0, bit = 1; slot < 2; slot++) {
                if (!((vars->done >> slot) & 1)) {
                    if (players[slot]->health <= 0.0f) {
                        vars->done |= bit << slot;
                    }
                    if (players[slot]->vehicle != 0 && players[slot]->vehicle->moby != 0) {
                        players[slot]->vehicle->moby->f67 = 9;
                        players[slot]->vehicle->detonate_time = 0;
                        players[slot]->vehicle->f2E8 = 0;
                    } else {
                        D_00221C60 = 1;
                        hero_take_damage(players[slot], 1000.0f);
                        players[slot]->explode_timer = 1;
                    }
                }
            }
        }
        if ((((u8)vars->done ^ 1) & 1) || !(vars->done & 2)) {
            player_tether_draw_countdown(moby, players[0], players[1]);
            callback_list_append(&draw_callbacks, player_tether_draw, moby);
            if (player_tether_hint_record[0] == 0) {
                message_request(0x2F53, 0x634, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
            }
        }
    } else {
        sound_stop_by_index(0, moby);
        vars->done = 0;
        restart(vars);
    }
}
